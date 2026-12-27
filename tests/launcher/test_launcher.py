"""Exercise the launcher with disposable prefixes and Wine/process stubs."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
import unittest


ROOT = Path(__file__).resolve().parents[2]
URI = 'misterhorsepm://callback?test=a%2Fb&value=two%20words'

SPY = '''#!/usr/bin/python3
import json, os, pathlib, sys
root = pathlib.Path(os.environ['TEST_STATE'])
name = pathlib.Path(sys.argv[0]).name
args = sys.argv[1:]
if any(arg.endswith('gpu-info.py') for arg in args):
    name = 'gpu-info'
with (root / 'calls.jsonl').open('a') as f:
    f.write(json.dumps([name, args, os.environ['WINEPREFIX'], os.environ['LINDOBE_HOME'],
                        os.environ.get('WINE_QUOTE_FILES'),
                        os.environ.get('LC_CTYPE'), os.environ.get('LC_ALL')]) + '\\n')
if name == 'wine':
    (root / 'wine-cwd').write_text(os.getcwd())
if name == 'wine' and args == ['tasklist']:
    counter = root / 'tasks'
    count = int(counter.read_text()) + 1 if counter.exists() else 1
    counter.write_text(str(count))
    if os.environ.get('TEST_RUNNING') == '1' and count <= int(os.environ.get('TEST_EXIT_AFTER', '100')):
        print(os.environ.get('TEST_EXE', 'Photoshop.exe') + ' 1234 Console')
elif name == 'wine' and args[:1] == ['tasklist'] and os.environ.get('TEST_LEFTOVER') == '1':
    if os.fork() == 0:   # a process that Wine's end left behind keeps the output open
        os.setsid()
        os.execv('/usr/bin/sleep', ['sleep', '12'])
elif name == 'wine' and args[0].endswith('winclose.exe') and args[1:2] == ['--state']:
    counter = root / 'states'   # what it says the first time, the second time and so on
    count = int(counter.read_text()) if counter.exists() else 0
    counter.write_text(str(count + 1))
    values = os.environ.get('TEST_STATES', 'window').split(',')
    value = values[min(count, len(values) - 1)]
    if value == 'error':
        sys.exit(1)
    print(value.replace('GROWING', str(count * 300)), end='\\r\\n')
elif name == 'gpu-info':
    print(os.environ.get('TEST_COMPUTE', ''))
elif name == 'python3':   # "lindobe off": does the server still hold its lock?
    sys.exit(1 if any(call.startswith('["wineserver"') for call in (root / 'calls.jsonl').read_text().splitlines()) else 0)
elif name == 'flatpak':
    os.execv(os.environ['TEST_LAUNCHER'], [os.environ['TEST_LAUNCHER']] + args[3:])
'''

GIO = '''
import sys
from gi.repository import Gio
if sys.argv[1] == 'default':
    app = Gio.AppInfo.get_default_for_uri_scheme('misterhorsepm')
    print(app.get_id() if app else '')
elif sys.argv[1] == 'visible':
    app = Gio.DesktopAppInfo.new_from_filename(sys.argv[2])
    assert app is not None
    print(app.should_show())
elif sys.argv[1] == 'files':
    import json
    results = []
    for path in sys.argv[2:]:
        file = Gio.File.new_for_path(path)
        mime = file.query_info('standard::content-type', Gio.FileQueryInfoFlags.NONE).get_content_type()
        app = Gio.AppInfo.get_default_for_type(mime, False)
        results.append([mime, app.get_id() if app else None])
    print(json.dumps(results))
elif sys.argv[1] == 'launch-file':
    file = Gio.File.new_for_path(sys.argv[2])
    mime = file.query_info('standard::content-type', Gio.FileQueryInfoFlags.NONE).get_content_type()
    app = Gio.AppInfo.get_default_for_type(mime, False)
    assert app is not None and app.launch([file], None)
else:
    app = Gio.DesktopAppInfo.new_from_filename(sys.argv[1])
    assert app is not None and app.supports_uris()
    assert app.launch_uris([sys.argv[2]], None)
'''

# How Photoshop's preset files begin
PRESETS = {'abr': b'\0\x06\0\x028BIMsamp', 'atn': b'\0\0\0\x10\0\0\0\x0f', 'asl': b'\0\x028BSL\0\x03',
           'grd': b'8BGR\0\x05', 'csh': b'cush\0\0\0\x02', 'pat': b'8BPT\0\x01'}


class LauncherTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(prefix='lindobe-launcher-')
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.source = self.root / 'source'
        for relative in (*(f'bin/{path.name}' for path in (ROOT / 'bin').iterdir() if path.is_file()),
                         'config/apps.txt', 'config/lindobe.xml', 'scripts/install-launchers.sh'):
            target = self.source / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(ROOT / relative, target)
        (self.source / 'lib').mkdir()
        (self.source / 'lib/winclose.exe').touch()
        self.home = self.root / 'wine home'
        self.prefix = self.home / 'prefix'
        self.data = self.root / 'data'
        self.apps = self.data / 'applications'
        self.state = self.root / 'state'
        self.state.mkdir()
        self.runtime = self.home / 'runtime/bin'
        self.runtime.mkdir(parents=True)
        for name in ('wine', 'wineserver', 'python3', 'sleep', 'nvidia-smi', 'flatpak', 'notify-send'):
            target = self.runtime / name
            target.write_text(SPY)
            target.chmod(0o755)
        self.env = dict(os.environ, HOME=str(self.root), LINDOBE_HOME=str(self.home),
                        WINEPREFIX=str(self.prefix), TEST_STATE=str(self.state),
                        TEST_LAUNCHER=str(self.source / 'bin/lindobe'),
                        XDG_DATA_HOME=str(self.data), XDG_DATA_DIRS=str(self.root / 'empty'),
                        XDG_CONFIG_HOME=str(self.root / 'config'),
                        XDG_CONFIG_DIRS=str(self.root / 'empty'),
                        XDG_CACHE_HOME=str(self.root / 'cache'),
                        PATH=f'{self.runtime}:/usr/bin:/bin')
        for key in ('LINDOBE_EXEC', 'REPORTS', 'TEST_RUNNING', 'TEST_STATES',
                    'TEST_EXIT_AFTER', 'TEST_EXE', 'GIO_EXTRA_MODULES'):
            self.env.pop(key, None)
        config = Path(self.env['XDG_CONFIG_HOME']) / 'lindobe/config'
        config.parent.mkdir(parents=True)
        config.write_text('REPORTS=off\n')
        fonts = self.prefix / 'drive_c/Program Files/Common Files/Adobe/Fonts'
        fonts.mkdir(parents=True)
        (fonts / 'MyriadPro-Regular.otf').touch()
        (self.prefix / 'drive_c/users/Public').mkdir(parents=True)
        (self.prefix / 'dosdevices').mkdir()
        (self.prefix / 'dosdevices/z:').symlink_to('/')
        (self.prefix / '.lindobe-drives-off').touch()   # no letters for the disks of the computer that runs the tests
        for line in (self.source / 'config/apps.txt').read_text().splitlines():   # every app "installed"
            _, _, folder, executable, _, _ = line.split('|')
            program = self.prefix / 'drive_c/Program Files/Adobe' / folder.replace('{year}', '2026') / executable
            program.parent.mkdir(parents=True, exist_ok=True)
            program.touch()
        self.file = self.root / "Second file & client's project.psd"
        self.file.touch()

    def run_script(self, relative, *args):
        return subprocess.run(['bash', str(self.source / relative), *map(str, args)],
                              env=self.env, text=True, capture_output=True, check=True, timeout=10)

    def calls(self, name):
        log = self.state / 'calls.jsonl'
        return [call for call in map(json.loads, log.read_text().splitlines())
                if call[0] == name] if log.exists() else []

    def launches(self):
        """Wine calls that start a program, excluding launcher diagnostics and cleanup."""
        return [call for call in self.calls('wine')
                if call[1][0] not in ('reg', 'tasklist', 'taskkill') and not call[1][0].endswith('winclose.exe')]

    def assert_not_killed(self):
        self.assertFalse(any(call[1][0] == 'taskkill' for call in self.calls('wine')))

    def test_missing_app_is_reported_without_starting_wine(self):
        shutil.rmtree(self.prefix / 'drive_c/Program Files/Adobe/Adobe After Effects 2026')
        result = subprocess.run(['bash', str(self.source / 'bin/lindobe'), 'aftereffects'], env=self.env,
                                text=True, capture_output=True, timeout=10)
        self.assertEqual(result.returncode, 1)
        self.assertIn('Adobe After Effects is not installed', result.stderr)
        self.assertEqual(self.launches(), [])

    def test_photoshop_warns_when_segoe_ui_is_missing(self):   # it freezes without the font (#197)
        result = self.run_script('bin/lindobe', 'photoshop')
        self.assertIn('Segoe UI is missing', result.stderr)
        self.assertEqual(len(self.launches()), 1)   # a warning, not a refusal

    def test_font_file_must_also_be_registered(self):
        fonts = self.prefix / 'drive_c/windows/Fonts'
        fonts.mkdir(parents=True)
        (fonts / 'SEGOEUI.TTF').touch()
        registry = self.prefix / 'system.reg'
        registry.write_text('"Meiryo"=str(7):"SEGOEUI.TTF,Segoe UI\\0"\n')   # a font link, not the font
        self.assertIn('Segoe UI is missing', self.run_script('bin/lindobe', 'photoshop').stderr)
        registry.write_text('"Segoe UI (TrueType)"="segoeui.ttf"\n')
        self.assertNotIn('Segoe UI', self.run_script('bin/lindobe', 'photoshop').stderr)

    def test_other_apps_do_not_warn_about_the_font(self):
        self.assertNotIn('Segoe UI', self.run_script('bin/lindobe', 'audition').stderr)

    def test_missing_compute_driver_is_named_where_it_is_seen(self):
        self.env['TEST_COMPUTE'] = "Premiere can't start"
        for app in 'premiere', 'encoder', 'aftereffects':   # a warning, not a refusal
            self.assertIn("WARNING: Premiere can't start", self.run_script('bin/lindobe', app).stderr)
            self.assertEqual(self.calls('gpu-info')[-1][1][-2:], ['compute', app])
        notes = [call[1] for call in self.calls('notify-send')]; self.assertEqual(len(notes), 3)
        self.assertEqual(notes[0][2:4] + notes[0][-1:], ['-u', 'critical', "Premiere can't start"])   # stays until it is closed
        self.assertEqual(len(self.launches()), 3)
        self.assertNotIn('WARNING: Premiere', self.run_script('bin/lindobe', 'illustrator').stderr)
        self.assertEqual(len(self.calls('gpu-info')), 3)   # the others aren't asked
        del self.env['TEST_COMPUTE']
        self.assertNotIn('WARNING', self.run_script('bin/lindobe', 'premiere').stderr)

    def test_newest_year_that_holds_the_program_is_started(self):
        (self.prefix / 'drive_c/Program Files/Adobe/Adobe Photoshop 2027').mkdir()   # left by an uninstall
        self.run_script('bin/lindobe', 'photoshop')
        self.assertEqual(self.launches()[-1][1][0], 'C:\\Program Files\\Adobe\\Adobe Photoshop 2026\\Photoshop.exe')

    def test_menu_migration_keeps_other_programs_adobewine_entries(self):
        self.apps.mkdir(parents=True, exist_ok=True)
        entry = '[Desktop Entry]\nType=Application\nName={0}\nExec={1}\n'
        (self.apps / 'adobewine-photoshop.desktop').write_text(entry.format('dev', '/src/AdobeWine/bin/adobe photoshop %F'))
        (self.apps / 'adobewine-illustrator.desktop').write_text(entry.format('old', '/usr/bin/adobewine illustrator %F'))
        (self.apps / 'adobewine-off.desktop').write_text(
            entry.format('old', 'flatpak run --command=adobewine io.github.le_birnes.AdobeWine off'))
        self.run_script('scripts/install-launchers.sh')
        self.assertTrue((self.apps / 'adobewine-photoshop.desktop').exists())
        self.assertFalse((self.apps / 'adobewine-illustrator.desktop').exists())
        self.assertFalse((self.apps / 'adobewine-off.desktop').exists())

    def test_visible_apps_receive_files_without_exit_delay(self):
        self.env.update(TEST_RUNNING='1', TEST_STATES='window')
        catalog = (ROOT / 'config/apps.txt').read_text().splitlines()
        for line in catalog:
            command, _, _, executable, _, _ = line.split('|')
            with self.subTest(app=command):
                self.env['TEST_EXE'] = executable.rsplit('/', 1)[-1]
                self.run_script('bin/lindobe', command, self.file)
                self.assertEqual(self.launches()[-1][1][-1],
                                 'Z:' + str(self.file).replace('/', '\\'))
        self.assertEqual(self.calls('sleep'), [])
        self.assert_not_killed()

    def test_creative_cloud_draws_in_its_own_process_only_on_wayland(self):   # its window is black otherwise
        for driver, own in (('x11', False), ('wayland', True)):
            (self.prefix / 'user.reg').write_text(f'[Software\\\\Wine\\\\Drivers] 1\n"Graphics"="{driver}"\n')
            self.run_script('bin/lindobe', 'cc')
            args = self.launches()[-1][1]
            self.assertEqual([a in args for a in ('--in-process-gpu', '--disable-gpu')], [own, own])
        self.run_script('bin/lindobe', 'photoshop')
        self.assertNotIn('--disable-gpu', self.launches()[-1][1])

    def test_lightroom_map_draws_in_its_own_process_only_on_wayland(self):   # the map is black otherwise
        photo = 'Z:' + str(self.file).replace('/', '\\')
        for driver, own in (('x11', []), ('wayland', ['--in-process-gpu', '--disable-gpu'])):
            (self.prefix / 'user.reg').write_text(f'[Software\\\\Wine\\\\Drivers] 1\n"Graphics"="{driver}"\n')
            self.run_script('bin/lindobe', 'lightroomclassic', self.file)
            self.assertEqual(self.launches()[-1][1][1:], own + [photo])

    def test_new_app_does_not_wait(self):
        self.run_script('bin/lindobe', 'photoshop', self.file)
        self.assertEqual(self.calls('sleep'), [])
        self.assert_not_killed()

    def test_leftover_of_wine_does_not_hold_the_launcher(self):
        self.env['TEST_LEFTOVER'] = '1'
        self.run_script('bin/lindobe', 'photoshop', self.file)   # gives up after 10 s
        self.assertEqual(len(self.launches()), 1)

    def test_multiple_files_keep_argument_boundaries(self):
        other = self.root / 'Another file.psd'
        other.touch()
        self.env.update(TEST_RUNNING='1', TEST_STATES='window')
        self.run_script('bin/lindobe', 'photoshop', self.file, other)
        self.assertEqual(self.launches()[-1][1][1:],
                         ['Z:' + str(path).replace('/', '\\') for path in (self.file, other)])
        self.assertEqual(self.calls('sleep'), [])
        self.assert_not_killed()

    def test_names_with_accents_without_the_language_of_the_system(self):   # ASCII otherwise, and Wine doesn't find the files
        self.env['PYTHONCOERCECLOCALE'] = '0'   # Python helps itself in the same way, which would hide a mistake here
        for given, expected in (({}, 'C.UTF-8'), ({'LANG': 'xx_YY.UTF-8'}, 'C.UTF-8'), ({'LC_ALL': 'xx_YY.UTF-8'}, 'C.UTF-8'),
                                ({'LC_ALL': 'C', 'LC_CTYPE': 'xx_YY.UTF-8'}, 'C.UTF-8'), ({'LANG': 'C.UTF-8'}, None)):
            for name in ('LANG', 'LC_ALL', 'LC_CTYPE'):
                self.env.pop(name, None)
            self.env.update(given)
            with self.subTest(given):
                self.run_script('bin/lindobe', 'photoshop', self.file)
                self.assertEqual(self.launches()[-1][5:], [expected, None])

    def test_files_get_quotes_as_from_explorer_but_not_for_your_own_programs(self):   # 0360, Lightroom Classic
        self.run_script('bin/lindobe', 'lightroomclassic', self.file)
        self.assertEqual(self.launches()[-1][4], '1')
        self.run_script('bin/lindobe', 'run', 'C:\\tool.exe', self.file)
        self.assertIsNone(self.launches()[-1][4])

    def kills(self):
        return [call[1] for call in self.calls('wine') if call[1][0] == 'taskkill']

    def start(self, states, **env):
        """Start Photoshop with a file while one is running already; TEST_STATES: how that one is, once a second."""
        self.env.update(TEST_RUNNING='1', TEST_STATES=states, **env)
        result = self.run_script('bin/lindobe', 'photoshop', self.file)
        self.assertEqual(self.launches()[-1][1][-1], 'Z:' + str(self.file).replace('/', '\\'))   # started in any case
        return result.stdout

    def test_app_that_closed_without_ending_is_ended(self):
        self.assertIn('was stuck closing', self.start('hidden 60000 5000'))
        self.assertEqual(len(self.calls('sleep')), 10)
        self.assertEqual(self.kills(), [['taskkill', '/f', '/im', 'Photoshop.exe']])

    def test_app_that_ends_late_is_not_killed(self):
        self.start('hidden 60000 5000,hidden 61000 5100,none')
        self.assertEqual(len(self.calls('sleep')), 2)
        self.assert_not_killed()

    def test_app_that_still_works_without_a_window_is_not_killed(self):   # it may be writing its files
        self.start('hidden 60000 GROWING')
        self.assertEqual(len(self.calls('sleep')), 60)
        self.assert_not_killed()

    def test_app_that_is_still_starting_is_not_killed(self):   # an impatient second double-click
        self.start(','.join(f'hidden {1000 * n} 5000' for n in range(25)) + ',window')
        self.assertEqual(len(self.calls('sleep')), 25)
        self.assert_not_killed()

    def test_nothing_happens_when_the_windows_are_unknown(self):
        self.assertIn('is still running', self.start('error'))
        self.assertEqual(self.calls('sleep'), [])
        self.assert_not_killed()

    def test_app_is_not_killed_when_the_second_look_fails(self):
        self.assertIn('is still running', self.start('hidden 60000 5000,error'))
        self.assert_not_killed()

    def test_creative_cloud_in_the_background_is_left_alone(self):   # its X only hides the window
        self.env.update(TEST_RUNNING='1', TEST_STATES='hidden 60000 5000', TEST_EXE='Creative Cloud.exe')
        self.run_script('bin/lindobe', 'cc')
        self.assertEqual(len(self.launches()), 1)
        self.assertEqual(self.calls('sleep'), [])
        self.assert_not_killed()

    def off(self, states, *args):
        info = self.prefix.stat()   # what the server of a running prefix holds
        lock = Path(f'/tmp/.wine-{os.getuid()}/server-{info.st_dev:x}-{info.st_ino:x}/lock')
        lock.parent.mkdir(parents=True, mode=0o700)
        self.addCleanup(shutil.rmtree, lock.parent)
        lock.touch()
        self.env.update(TEST_RUNNING='1', TEST_STATES=states)
        return subprocess.run(['bash', str(self.source / 'bin/lindobe'), 'off', *args],
                              env=self.env, text=True, capture_output=True, timeout=30)

    def test_off_waits_for_an_app_that_may_be_asking(self):
        result = self.off('window')
        self.assertEqual(result.returncode, 1)
        self.assertIn('maybe asking to save', result.stdout)
        self.assertEqual(self.calls('wineserver'), [])

    def test_off_ends_an_app_that_has_closed_its_window(self):
        result = self.off('hidden 60000 5000')
        self.assertEqual(result.returncode, 0)
        self.assertIn('did not end', result.stdout)
        self.assertEqual(len(self.calls('sleep')), 10)
        self.assertEqual([call[1] for call in self.calls('wineserver')], [['-k']])

    def test_off_does_not_end_an_app_that_still_works(self):
        result = self.off('hidden 60000 GROWING')
        self.assertEqual(result.returncode, 1)
        self.assertIn('still working', result.stdout)
        self.assertEqual(self.calls('wineserver'), [])

    def gio(self, *args):
        available = subprocess.run(['/usr/bin/python3', '-c', 'from gi.repository import Gio'],
                                   capture_output=True)
        if available.returncode:
            self.skipTest('PyGObject is needed for desktop URI dispatch checks')
        return subprocess.run(['/usr/bin/python3', '-c', GIO, *map(str, args)],
                              env=self.env, capture_output=True, text=True, check=True, timeout=10)

    def install_handler(self):
        if not all(shutil.which(name) for name in ('update-desktop-database', 'update-mime-database')):
            self.skipTest('desktop-file-utils and shared-mime-info are needed for MIME checks')
        self.run_script('scripts/install-launchers.sh')
        handler = self.apps / 'lindobe-misterhorse.desktop'
        subprocess.run(['desktop-file-validate', str(handler)], check=True, capture_output=True)
        return handler

    def launch_handler(self, handler):
        self.gio(handler, URI)
        deadline = time.monotonic() + 5
        while not self.launches() and time.monotonic() < deadline:
            time.sleep(0.02)
        calls = self.launches()
        self.assertEqual(len(calls), 1)
        self.assertEqual(calls[0][1], [str(self.prefix / 'drive_c/Program Files/'
                                        'Mister Horse Product Manager/ProductManager.exe'), URI])
        self.assertEqual(calls[0][2:4], [str(self.prefix), str(self.home)])
        self.assertEqual((self.state / 'wine-cwd').read_text(), str(self.prefix / 'drive_c'))
        self.assertEqual(self.calls('sleep'), [])
        self.assert_not_killed()

    def test_protocol_is_available_before_install_and_registration_is_idempotent(self):
        handler = self.install_handler()
        self.assertEqual(self.gio('default').stdout.strip(), handler.name)
        self.assertEqual(self.gio('visible', handler).stdout.strip(), 'False')
        contents = handler.read_text()
        self.run_script('scripts/install-launchers.sh')
        self.assertEqual(handler.read_text(), contents)
        self.launch_handler(handler)
        self.assertFalse((Path(self.env['XDG_CONFIG_HOME']) / 'mimeapps.list').exists())

    def test_installed_manager_is_visible_and_remains_uri_handler(self):
        executable = self.prefix / 'drive_c/Program Files/Mister Horse Product Manager/ProductManager.exe'
        executable.parent.mkdir(parents=True)
        executable.touch()
        handler = self.install_handler()
        self.assertEqual(self.gio('visible', handler).stdout.strip(), 'True')
        self.assertEqual(self.gio('default').stdout.strip(), handler.name)
        self.launch_handler(handler)
        executable.unlink()
        self.install_handler()
        self.assertEqual(self.gio('visible', handler).stdout.strip(), 'False')

    def test_manager_uses_c_drive_and_preserves_relative_file_arguments(self):
        programs = [r'C:\Program Files\Mister Horse Product Manager\ProductManager.exe',
                    'c:/PROGRAM FILES/Mister Horse Product Manager/ProductManager.exe',
                    str(self.prefix / 'drive_c/Program Files/Mister Horse Product Manager/ProductManager.exe')]
        project = Path(os.path.relpath(self.file))
        for program in programs:
            with self.subTest(program=program):
                self.run_script('bin/lindobe', 'run', program, project)
                self.assertEqual((self.state / 'wine-cwd').read_text(), str(self.prefix / 'drive_c'))
                self.assertEqual(self.launches()[-1][1][-1], 'Z:' + str(project.resolve()).replace('/', '\\'))

    def test_other_programs_keep_the_callers_working_directory(self):
        self.run_script('bin/lindobe', 'run', r'C:\Other\ProductManager.exe')
        self.assertEqual((self.state / 'wine-cwd').read_text(), os.getcwd())

    def test_callback_preserves_custom_prefix_and_quoted_arguments(self):
        self.prefix = self.root / 'préfixe % " $ ` \\ & space'
        self.env['WINEPREFIX'] = str(self.prefix)
        (self.prefix / 'drive_c').mkdir(parents=True)
        self.launch_handler(self.install_handler())

    def test_flatpak_command_receives_callback(self):
        self.env['LINDOBE_EXEC'] = 'flatpak run --command=lindobe io.github.le_birnes.LinDobe'
        self.launch_handler(self.install_handler())
        self.assertEqual(self.calls('flatpak')[0][1][:3],
                         ['run', '--command=lindobe', 'io.github.le_birnes.LinDobe'])

    def test_removal_unregisters_protocol_and_preserves_other_apps(self):
        self.install_handler()
        other = self.apps / 'unrelated.desktop'
        other.write_text('[Desktop Entry]\nType=Application\nName=Other\nExec=true\n')
        self.run_script('scripts/install-launchers.sh', '--remove')
        self.assertTrue(other.exists())
        self.assertFalse(list(self.apps.glob('lindobe-*.desktop')))
        self.assertEqual(self.gio('default').stdout.strip(), '')

    def test_existing_protocol_preference_is_preserved(self):
        self.apps.mkdir(parents=True)
        (self.apps / 'other-manager.desktop').write_text(
            '[Desktop Entry]\nType=Application\nName=Other Manager\nExec=true %u\n'
            'MimeType=x-scheme-handler/misterhorsepm;\n')
        preferences = Path(self.env['XDG_CONFIG_HOME']) / 'mimeapps.list'
        contents = ('[Default Applications]\n'
                    'x-scheme-handler/misterhorsepm=other-manager.desktop;\n'
                    'text/plain=editor.desktop;\n')
        preferences.write_text(contents)
        self.install_handler()
        self.assertEqual(preferences.read_text(), contents)
        self.assertEqual(self.gio('default').stdout.strip(), 'other-manager.desktop')
        self.run_script('scripts/install-launchers.sh', '--remove')
        self.assertEqual(preferences.read_text(), contents)

    def install_native_apps(self, commands):
        for line in (self.source / 'config/apps.txt').read_text().splitlines():
            command, _, folder, executable, _, _ = line.split('|')
            if command in commands:
                path = self.prefix / 'drive_c/Program Files/Adobe' / folder.replace('{year}', '2026') / executable
                path.parent.mkdir(parents=True, exist_ok=True)
                path.touch()
        self.install_handler()
        for handler in self.apps.glob('lindobe-*.desktop'):
            subprocess.run(['desktop-file-validate', str(handler)], check=True, capture_output=True)

    def native_files(self):
        extensions = {
            'photoshop': ('psd', 'psb', 'psdt'),
            'illustrator': ('ai', 'ait'),
            'aftereffects': ('aep', 'aepx', 'aet'),
            'premiere': ('prproj',),
            'audition': ('sesx',),
            'indesign': ('indd', 'indt', 'indb', 'indl', 'idml', 'idap'),
            'incopy': ('icml', 'icmt', 'icma', 'icap'),
            'animate': ('fla', 'xfl'),
            'lightroomclassic': ('lrcat',),
        }
        files = {}
        for command, suffixes in extensions.items():
            for suffix in suffixes:
                path = self.root / f"Client's project & review.{suffix}"
                path.write_bytes(b'<?xml version="1.0"?><project/>')
                files[path] = command
        for suffix, contents in PRESETS.items():
            path = self.root / f"Client's brushes & more.{suffix}"
            path.write_bytes(contents)
            files[path] = 'photoshop'
        return files

    def test_native_formats_are_recognized_and_associated_with_installed_apps(self):
        files = self.native_files()
        self.install_native_apps(set(files.values()))
        for path in list(files):
            uppercase = path.with_suffix(path.suffix.upper())
            uppercase.write_bytes(path.read_bytes())
            files[uppercase] = files[path]
        results = json.loads(self.gio('files', *files).stdout)
        for path, (mime, handler) in zip(files, results):
            with self.subTest(file=path.name):
                self.assertNotIn(mime, ('text/plain', 'application/xml', 'application/octet-stream'))
                self.assertEqual(handler, f'lindobe-{files[path]}.desktop')
        self.assertFalse((Path(self.env['XDG_CONFIG_HOME']) / 'mimeapps.list').exists())

    def test_other_files_with_a_presets_name_stay_what_they_are(self):
        self.install_native_apps({'photoshop'})
        self.env['XDG_DATA_DIRS'] = '/usr/share'   # the desktop's own types
        others = {'aliases.csh': b'alias ls ls -F\n', 'run.csh': b'#!/bin/csh\necho hi\n', 'table.asl': b'DefinitionBlock ("x")\n',
                  'gimp.pat': b'\0\0\0\x1c\0\0\0\x01\0\0\0\x08\0\0\0\x08\0\0\0\x01GPATtest\0' + bytes(64),
                  'map.grd': b'DSBB' + bytes(40)}
        for name, contents in others.items(): (self.root / name).write_bytes(contents)
        for name, contents in PRESETS.items(): (self.root / f'mine.{name}').write_bytes(contents)
        for path, (mime, _) in zip(others, json.loads(self.gio('files', *(self.root / name for name in others)).stdout)):
            with self.subTest(file=path): self.assertNotEqual(mime, 'application/x-photoshop-preset')
        mine = [self.root / f'mine.{name}' for name in PRESETS]
        for path, (mime, handler) in zip(mine, json.loads(self.gio('files', *mine).stdout)):
            with self.subTest(file=path.name):
                self.assertEqual((mime, handler), ('application/x-photoshop-preset', 'lindobe-photoshop.desktop'))

    def test_plugin_packages_open_with_the_plugin_command(self):
        self.install_native_apps(set())
        for name in ("Client's panel & more.ccx", 'Bodymovin (1).ZXP'):
            package = self.root / name
            package.write_bytes(b'PK\x03\x04')
            self.assertEqual(json.loads(self.gio('files', package).stdout)[0],
                             ['application/x-adobe-plugin', 'lindobe-plugin.desktop'])
            self.gio('launch-file', package)
            command = ['-B', str(self.source / 'scripts/plugin.py'), str(package)]
            deadline = time.monotonic() + 5
            while command not in [call[1] for call in self.calls('python3')] and time.monotonic() < deadline: time.sleep(0.02)
            self.assertIn(command, [call[1] for call in self.calls('python3')])
        self.assertEqual(self.launches(), [])   # plugin.py starts what it needs
        self.assertIn('NoDisplay=true', (self.apps / 'lindobe-plugin.desktop').read_text())

    def test_an_update_brings_new_file_types_and_leaves_changes_alone(self):
        self.install_native_apps({'photoshop', 'aftereffects'})
        types = self.data / 'mime/packages/lindobe.xml'
        plugin, photoshop = self.apps / 'lindobe-plugin.desktop', self.apps / 'lindobe-photoshop.desktop'
        full = types.read_text()
        def before_the_update():
            types.write_text(full.replace('application/x-photoshop-preset', 'application/x-old').replace('application/x-adobe-plugin', 'application/x-older'))
        before_the_update()
        plugin.unlink()
        (self.apps / 'lindobe-animate.desktop').unlink()             # the user took it out of the menu
        photoshop.write_text('[Desktop Entry]\nType=Application\nName=My Photoshop\nExec=env MY=1 photoshop %F\nMimeType=image/tiff\n')
        def start():
            self.run_script('bin/lindobe', 'premiere')
            deadline = time.monotonic() + 5
            while types.read_text() != full and time.monotonic() < deadline: time.sleep(0.02)
            time.sleep(0.5)
        start()
        self.assertEqual(types.read_text(), full)
        self.assertEqual(photoshop.read_text(), '[Desktop Entry]\nType=Application\nName=My Photoshop\nExec=env MY=1 photoshop %F\n'
                                                'MimeType=image/tiff;application/x-photoshop-preset;\n')
        self.assertTrue(plugin.exists())
        self.assertFalse((self.apps / 'lindobe-animate.desktop').exists())
        plugin.unlink()                                              # taken out as well: it stays out
        start()
        self.assertFalse(plugin.exists())
        # another LinDobe's entries, and no entries at all
        before_the_update()
        old = types.read_text()
        off = self.apps / 'lindobe-off.desktop'
        off.write_text(off.read_text().replace('Exec=', 'Exec=/elsewhere'))
        self.run_script('bin/lindobe', 'premiere')
        time.sleep(0.5)
        self.assertEqual(types.read_text(), old)

    def test_file_manager_dispatch_preserves_project_path(self):
        files = self.native_files()
        self.install_native_apps(set(files.values()))
        for path, command in files.items():
            with self.subTest(file=path.name):
                before = len(self.launches())
                self.gio('launch-file', path)
                deadline = time.monotonic() + 5
                while len(self.launches()) < before + 1 and time.monotonic() < deadline:
                    time.sleep(0.02)
                call = self.launches()[-1]
                entry = next(line.split('|') for line in (self.source / 'config/apps.txt').read_text().splitlines()
                             if line.startswith(command + '|'))
                executable = 'C:\\Program Files\\Adobe\\' + '/'.join(
                    (entry[2].replace('{year}', '2026'), entry[3])).replace('/', '\\')
                self.assertEqual(call[1][0], executable)
                self.assertEqual(call[1][-1], 'Z:' + str(path).replace('/', '\\'))
        self.assert_not_killed()

    def test_flatpak_command_receives_native_project(self):
        self.env['LINDOBE_EXEC'] = 'flatpak run --command=lindobe io.github.le_birnes.LinDobe'
        self.install_native_apps({'aftereffects'})
        project = self.root / "Client's project & review.aep"
        project.write_text('test')
        self.gio('launch-file', project)
        deadline = time.monotonic() + 5
        while not self.launches() and time.monotonic() < deadline:
            time.sleep(0.02)
        self.assertEqual(self.calls('flatpak')[0][1],
                         ['run', '--command=lindobe', 'io.github.le_birnes.LinDobe',
                          'aftereffects', str(project)])
        self.assertEqual(self.launches()[-1][1][-1], 'Z:' + str(project).replace('/', '\\'))

    def test_native_registration_preserves_preferences_and_removes_only_owned_types(self):
        self.install_native_apps({'aftereffects', 'indesign'})
        preferences = Path(self.env['XDG_CONFIG_HOME']) / 'mimeapps.list'
        other = self.apps / 'other-editor.desktop'
        other.write_text('[Desktop Entry]\nType=Application\nName=Other Editor\nExec=true %F\n'
                         'MimeType=application/x-aftereffects;application/pdf;text/plain;\n')
        contents = ('[Default Applications]\napplication/x-aftereffects=other-editor.desktop;\n'
                    'application/pdf=other-editor.desktop;\ntext/plain=other-editor.desktop;\n')
        preferences.write_text(contents)
        package = self.data / 'mime/packages/unrelated.xml'
        package.write_text('<mime-info xmlns="http://www.freedesktop.org/standards/shared-mime-info">'
                           '<mime-type type="application/x-unrelated">'
                           '<glob pattern="*.unrelated"/></mime-type></mime-info>')
        self.run_script('scripts/install-launchers.sh')
        source = self.data / 'mime/packages/lindobe.xml'
        registered = source.read_bytes()
        self.run_script('scripts/install-launchers.sh')
        self.assertEqual(source.read_bytes(), registered)
        self.assertEqual(preferences.read_text(), contents)
        project = self.root / 'Project.aep'
        project.write_text('test')
        self.assertEqual(json.loads(self.gio('files', project).stdout)[0][1], other.name)
        self.run_script('scripts/install-launchers.sh', '--remove')
        self.assertFalse(source.exists())
        self.assertTrue(package.exists())
        self.assertEqual(preferences.read_text(), contents)
        self.assertNotIn('*.aep', (self.data / 'mime/globs2').read_text())
        self.assertIn('*.unrelated', (self.data / 'mime/globs2').read_text())

    def test_uninstalled_apps_are_not_advertised_as_handlers(self):
        shutil.rmtree(self.prefix / 'drive_c/Program Files/Adobe')   # setUp installs every app
        self.install_native_apps({'aftereffects'})
        files = self.native_files()
        results = json.loads(self.gio('files', *files).stdout)
        for path, (_, handler) in zip(files, results):
            expected = 'lindobe-aftereffects.desktop' if files[path] == 'aftereffects' else None
            self.assertEqual(handler, expected)


if __name__ == '__main__':
    unittest.main()
