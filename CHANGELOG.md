# Changelog

## 0.9.7 - 2027-01-02

- **No more gaps in Premiere Pro's sound.** About twice in 25 seconds it stopped for 0.1 to 0.2 s, because starting a small helper
  program held up the whole app. Other large apps no longer stall for a moment either when they start a program (patch 0379).
- **Premiere Pro's panels recover when the graphics driver drops them.** Rarely, the timeline and the other panels stopped changing
  while the app went on working. They come back by themselves now; other apps that draw with Direct2D can recover too (patch 0380).
- **Audition records from the input you choose.** Only the default input worked; any other one, a USB audio interface for instance,
  gave "The default input device appears connected, but is not responding". Inputs and outputs also show their full names now, and
  an interface with two inputs shows both (patch 0381).
- **Sound devices you plug in appear right away.** Audition and other apps listed them only once, at their start. Plug in an
  interface or a headset while the app runs and it is there; pull it out and the app knows. With PipeWire or PulseAudio (patch 0382).
- **Audition's Spot Healing Brush heals.** It said "Auto Heal" but changed nothing (patch 0383).
- **Everybody is named.** [CREDITS.md](CREDITS.md) lists the people whose code, tests and reports are in LinDobe, and this change log
  says who contributed what. A check makes sure nobody is left out again.

## 0.9.6 - 2027-01-01

- **Eyedroppers pick the color you click.** In Premiere Pro, the eyedroppers of Color Key and Ultra Key always picked black. Other
  programs that read colors from the screen gain from it too. Needs XWayland 23.1 or later (patch 0377).
- **Premiere Pro's drop-down lists are no longer see-through** (patch 0378).
- **Flatpak: downloads by Adobe's 32-bit installers no longer hang** with "stack smashing detected" in the log. Found, explained and
  given a test program by telefonsquid (#278).

## 0.9.5 - 2026-12-31

- **Menus work with a tablet pen.** A menu opened with the pen could hang: nothing in it reacted, it didn't close, and the pointer
  was stuck to it. Touch screens use the same messages, so they should gain from it too; only a pen was tested (patch 0376).
- **Lightroom no longer minimizes itself again after a click on its taskbar entry.** It happened now and then on KDE.
  Contributed by nsoft-dev (patch 0375).

## 0.9.4 - 2026-12-31

- **Japanese, Chinese and Korean are shown everywhere.** In new installations, menus, dialogs and lists had boxes or nothing in their place, and Chinese and Korean text got Japanese letter shapes. LinDobe now takes the fonts of your system; install one such as Noto Sans CJK if you have none (patches 0369, 0370, 0372 and 0373).
- **Typing Japanese, Chinese and Korean with Fcitx 5 or IBus.** The suggestions and the text you are composing appear where the text is, in the apps' documents and in their fields (patch 0368). It also works when the desktop doesn't set `XMODIFIERS`, as KDE on Wayland (patch 0374).
- **Acrobat opens a second PDF with a Japanese name.** It said "Acrobat failed to send a DDE command" (patch 0371).
- **Files with accents in their names open on every computer.** Wine reads names in the encoding of your system's language. If that language isn't installed, in the Flatpak for example, a file like "São João.psd" couldn't be found. LinDobe uses UTF-8 then, as nearly every computer does.
- **Lightroom Classic's filmstrip reaches the last photo of a large folder.** On a 4K screen it ended at about photo 278, and later photos could only be reached in the grid. Contributed by eriksimonic (patch 0364).
- **The desktop's file dialogs stay above the app in native Wayland mode.** A click on the app covered them. COSMIC's own dialog doesn't take part yet. Contributed by eriksimonic (patch 0365).
- **The mouse pointer over web panels in native Wayland mode.** The app's window couldn't read the panel's pointer. Contributed by martirale, from GE-Proton (by GloriousEggroll and NEDOSTUPN0) (patch 0366).
- **Photoshop's menu is no longer cut off when Hyprland tiles its window** in native Wayland mode. Contributed by martirale (patch 0367).

## 0.9.3 - 2026-12-27

- **Plug-in packages open with a double-click.** LinDobe shows what is in a `.ccx` or `.zxp` file and asks, then Adobe's own installer puts it in place. In a terminal: `lindobe plugin`. The new page [Plug-ins and presets](docs/PLUGINS.md) also covers the other kinds of plug-ins.
- **Photoshop's brushes, actions, patterns, gradients, styles and shapes open with a double-click, too.** Files of other programs with the same endings keep theirs.
- **New file types arrive with an update.** Until now they came only with `lindobe launchers`. Entries that you have changed or removed stay as they are.
- **Premiere and Media Encoder say what they are missing.** On AMD and Intel graphics without the OpenCL driver of the card's maker, the 2027 versions show "No graphics processor suitable for GPU-accelerated rendering was found" and only "Exit". LinDobe now names the package to install, also in a notification when you start them from the menu. The Flatpak has these drivers inside.
- **Laptops with Intel graphics of the 5th to 10th generation** (2015 to 2020, for example UHD 620) can start Premiere and Media Encoder 2027. Intel's current OpenCL driver leaves these chips out, so `lindobe setup` fetches the older one from Intel on such a computer, 150 MB; LinDobe's window does it by itself after the update. Adobe also didn't recognize the chips from before 2018, which was a gap in our DXVK. Tested without such a laptop, with Intel's driver pretending to have a UHD 620: if you have one, please tell us how it goes.
- **Pictures are up to date at once.** Panels of extensions and Creative Cloud's pages often showed the state before your last click until you moved the mouse. The same happened to previews while an app was busy, and to the last picture of a quick sequence (patch 0356).
- **After Effects' panels fill their place after a change of the workspace.** Some were squeezed beside a black strip until something in them changed, and the title of the Properties panel could be a row of bars (patch 0357 and a fix from DXVK 3.2).
- **Fixes in LinDobe's DXVK also reach you when you start the apps from the menu.** This file lies in your prefix, and after an update only LinDobe's window and `lindobe setup` renewed it. Now the start of an app does it, too. A DXVK that you installed yourself stays.
- **A file you open from the file manager brings its app to the front.** When the app was open already, the file opened behind the file manager, and a second click on the app in the menu seemed to do nothing (patch 0359).
- **An open Lightroom Classic takes every photo from the file manager.** It ignored those without a space in their path (patch 0360).
- **Opening an app again too early no longer loses the file.** When you open a file while its app is still starting, or still ending after you closed it, LinDobe waits until the app can take it. Before, it could end the app that was just starting, and with Wine's Wayland driver nothing opened at all.
- **Creative Cloud comes back at once** after you closed its window. LinDobe took the hidden program for a stuck one, ended it and started it again, which took more than ten seconds.
- **`lindobe off` ends an app that has closed its window but hangs.** It said the app may be asking to save, although there was nothing to see.
- **A warning at the start of an app no longer holds it up** on desktops without a notification service, where it could take a minute.
- **An app no longer hangs by chance when one of its windows or panels closes.** If another part of the app changed that window at the same moment, the app could wait forever, with a busy processor. An empty command from another program had the same effect. Both faults are in Wine itself (patches 0362, 0363).
- **Lists of files no longer harm the app that shows them.** For each After Effects project in Bridge or in Wine's Open dialog, Wine closed something else the app had open, by mistake. So Bridge could stay in the background after you closed it, and other apps could get into trouble at random. InDesign's documents also have their icon now (patch 0361).
- **Programs whose dialogs turn pages no longer crash.** That can happen with your own C# or VB.NET program when it shows a .NET TaskDialog with several pages (patch 0358).
- **No more scraps of text in Lightroom Classic's Preferences.** After a change of the page, bits of the previous one stayed beside and below the titles of the frames and in the separator lines (patches 0354 and 0355).

## 0.9.2 - 2026-12-27

- **"Report a problem" works with a normal log.** GitHub answered with an error page, because it takes only so much text in an address. The page gets the main part now, and the whole report is in your clipboard. **Copy** is new: for people without a GitHub account, who can paste it into a comment. And what you type right after the question opens isn't lost any more.
- **Reports say what the graphics drivers offer.** The Vulkan and OpenCL devices with their driver versions are in every report. In the Flatpak they were missing, and the distribution, too. With an AMD card, the report also names its chip and says whether OpenCL can use it.
- **Photoshop's check marks and arrows can be seen in its dark menus.** They were black on dark grey (patch 0349).
- **Clean corners in the new look.** Its menus had black corners, and in its dark version fields and lists had white dots at theirs, for example in Lightroom Classic's export window (patches 0350 and 0351).
- **The buttons in the title bar can be seen in the light look.** Minimize, maximize and close were light grey on white, in Premiere, After Effects and all dialogs for example (patch 0353).
- **InDesign's blue dots beside new functions no longer have a black box around them** (patch 0352).
- **`lindobe version` and `lindobe help`.** Both are commands now, and the help lists all of them: the last ones were missing. In the Flatpak, a command that doesn't run Wine is done at once in a pipe or a script, too. It kept them waiting for two minutes.

## 0.9.1 - 2026-12-26

- **A click beside Lightroom Classic's "What's New" no longer hides it.** The dark layer behind it came to the front, and nothing in the program reacted any more. On KDE, dialogs also keep the keyboard now when you click the window behind them, for example in Acrobat. Esc and Enter did nothing before (patch 0345).
- **Windows behave better on GNOME and Cinnamon.** The programs aren't minimized any more while you are on another workspace. On GNOME, windows open where the program wants them, not lower by the height of the title bar, and they get their size back when you leave full screen (patches 0346 to 0348).
- **Lightroom Classic's panorama and HDR windows take every click.** After you had worked in another window and came back, none of their buttons reacted, not even Cancel, until you clicked the Boundary Warp slider. In the dark look, their buttons for the projection and the deghost amount are dark now; they were white with white text. Contributed by eriksimonic (#242, patches 0341 and 0342).
- **Greyed-out texts in Lightroom Classic's windows can be read in the dark look.** "Add to Stack" in the export window was nearly invisible, for example, and the titles of the groups in its preferences were black (patches 0343 and 0344).
- **C# and VB.NET programs can control the Adobe apps from outside.** That needs Microsoft's own .NET Framework, which ended with an error at its start until now. The new page [Control the apps with your own program](docs/OWN-TOOLS.md) shows how to install it, and what programs in other languages need, Visual Basic 6 for example (patch 0337).
- **InDesign describes all of its commands to other programs.** It does that in a file it writes at its first start. Some parts couldn't be read from there, spreads and master spreads for example (patch 0338).
- **Some programs made with Visual Basic 6 no longer crash at their start,** such as PhotoDemon (patch 0339).
- **Lightroom Classic's map works in native Wayland mode.** It stayed black. This only concerns you if you switched Wine to its Wayland driver yourself, and you have to start Lightroom Classic with LinDobe's menu entry or `lindobe lightroomclassic`. Contributed by eriksimonic (#241).

## 0.9.0 - 2026-12-26

- **Creative Cloud shows new versions and updates again.** Its Apps page stayed as it was on the day you installed it: it offered no updates, and listed apps you already had as not installed when they were newer than that. Now it reads Adobe's current list each time it starts, and updates install from there (patch 0313).
- **DxO PureRAW 6 works without setting anything by hand (#212),** on its own and from Lightroom Classic's plug-in, with the graphics card doing the processing. Install it with `lindobe run`. What it needs is set only for PureRAW, so your Adobe apps don't change. Contributed by eriksimonic (#219, patch 0312).
- **DxO PureRAW 6 no longer loses a photo that takes longer than 5 seconds.** Its window lost contact with the helper that does the processing, so the photo never came back, not even to Lightroom Classic. Other programs that wait quietly for an answer in the same way are helped too. Contributed by eriksimonic (#230, patch 0321).
- **"Show in Explorer" opens your desktop's file manager** with the file selected, in Photoshop and Lightroom Classic for example. New installations start with that; in yours, `lindobe files desktop` turns it on, together with your desktop's own Open and Save dialogs, and `lindobe files wine` turns both off. Dialogs with an app's own buttons, like Photoshop's, stay as they are. Contributed by eriksimonic (#232, patches 0323 and 0324, with 0331 on top).
- **Bridge opens maximized, as on Windows.** It came up in its normal size at every start, and Audition did at times. Both maximize their window right after it appears, and that got lost (patch 0334).
- **Lightroom Classic's title shows the right module.** It was always one behind, "Library" while you were in Develop. Other programs that change their title in the same way are fixed, too (patch 0335).
- **The labels in Photoshop's Adjustments panel no longer overlap.** "Presets" and "Single adjustments" lay on top of each other (patch 0315).
- **Photoshop's scroll bars stay dark.** The ones beside a picture turned white when the mouse left them (patch 0316).
- **Signs instead of empty boxes.** When an app's font lacks a sign, such as ●, an arrow or a mathematical one, Windows takes it from another font. Wine knew none for many of them, so Audition's status line had boxes, for example. Colour emoji can't be drawn yet (patch 0336).
- **No crash when a window gets too narrow for a file name.** It happened with names shortened in the middle and at the end, in Lightroom Classic for example. Contributed by eriksimonic (#234, patch 0326).
- **Deleting a linked folder in an app no longer deletes the real folder.** If you had put a link in LinDobe's Windows drive, for example to a media folder on another disk, an app that deleted or renamed it did that to the real folder and left a broken link behind. Now it only changes the link, as on Windows (patch 0314).
- **A graphics card that Adobe turned off is tried again.** When one start of Lightroom Classic or Photoshop is cut short, Camera Raw stops using the card for good. LinDobe now has it tried once more at the next start. Contributed by eriksimonic (#233).
- **The first app starts about 3 seconds sooner.** One of Adobe's background services asked for Windows' security service while it was starting itself, and Wine waited for nothing each time. Contributed by eriksimonic (#228, patch 0318).
- **Less work in the background for Lightroom Classic and other apps with many windows.** They ask all the time how their windows are arranged. Each question went to Wine's central service, now the answer is right there, about fifty times faster. In native Wayland mode, moving a panel also no longer sends the whole picture of the window again. Contributed by eriksimonic (#235, patches 0328 and 0329).
- **Photoshop and the other apps end cleanly when LinDobe is stopped at the same moment.** The launcher asked Wine which programs were running, and if Wine ended just then, a leftover of that question kept the launcher waiting forever. It now reads the answer from a file, so nothing can hold it.
- **A program that looks for windows in a bad moment can't freeze everything any more.** If it started its search at a window that was just being created or closed, Wine's central service got stuck, and every app with it. We found this in a stress test, nobody had reported it (patch 0333).
- **Spaces at the end of a line work as on Windows.** In programs that use Windows' own text layout, the text cursor and the selection had no place behind them, centred text could be slightly off, and a text made of spaces only could crash the program (patch 0317).
- **LinDobe also works without a `Z:` drive.** If you had removed that letter, which gives Windows programs all of your Linux files, `lindobe theme` did nothing and files opened from the file manager weren't found (#219).
- **An installation that was moved out of the Flatpak works.** Fonts still pointed into the Flatpak, and Creative Cloud crashed because it found no Tahoma. Without a `Z:` drive, the shader cache of apps with Direct3D 12 works now, too, so they don't have to prepare their shaders again at every start. Contributed by eriksimonic (#233).
- **Creative Cloud works in native Wayland mode.** This entry and the next three only concern you if you switched Wine to its Wayland driver yourself. Creative Cloud's window stayed black, and its icon was in a small window of its own in the middle of the screen. The window draws now, and the icons of Windows programs sit in your desktop's panel, with their messages as normal notifications. Contributed by eriksimonic (#229, patches 0319 and 0320).
- **A minimized window stays minimized in native Wayland mode.** It came straight back on KDE, GNOME and COSMIC, a maximized Lightroom Classic or Creative Cloud for example. A click in the panel or dock brings it back as it was. Contributed by eriksimonic (#231, patch 0322, with 0330 on top).
- **Full-screen-sized windows can be maximized and restored in native Wayland mode.** On KDE without a panel, or with one that hides, the button, a double click on the title and the desktop's shortcuts did nothing, and Lightroom Classic could end up partly outside the screen (patch 0332).
- **Lightroom Classic in native Wayland mode: no dark box over the title any more,** and the photo's info text is a part of the window instead of floating above everything. Contributed by eriksimonic (#234, patches 0325 and 0327).

## 0.8.9 - 2026-12-25

- **LinDobe has a mascot.** A small pixel dog sits in the LinDobe window, in the installer and beside your apps. It hammers while LinDobe sets itself up, holds the key when you sign in, looks worried when something went wrong and takes a nap when nothing happens. If animations are off in your desktop's settings, it sits still.
- **The dog may ask for a treat.** Its little speech balloon beside "Your apps" opens a page where you can treat it, if you like LinDobe and are feeling generous.
- **A modern look for menus and dialogs, light or dark like your desktop.** Flat title bars and controls, menus with round corners, and dark dialogs that are dark all the way through. New installations have it from the start. If you already use LinDobe, nothing changes until you want it: `lindobe theme auto` turns it on, `lindobe theme light` or `dark` picks one side, and `lindobe theme classic` brings your old look back. Contributed by eriksimonic (#216, patches 0300-0302, 0304, 0306, 0308, 0309); the setting is patch 0311.
- **Lightroom Classic's dialogs can be scrolled with their scroll bars.** In Export, for example, the bar on the right was two tall buttons that did nothing. The preset list there no longer has a black area either. Contributed by eriksimonic (#216, patches 0305 and 0307).
- **Menus are no longer cut off at the edge of the window in native Wayland mode** on desktops such as COSMIC. Contributed by eriksimonic (#216, patch 0303).
- **Photoshop no longer loses a click or brush stroke about two minutes after it starts.** Adobe's background service then brought an invisible window to the front. Nothing changed on screen, but Photoshop ignored the next click on the picture (patch 0310).
- **Programs see the serial number of the right disk.** On a PC with more than one disk, `C:` got the serial of whichever disk was listed last, and that could change when a disk was plugged in. DxO PureRAW 6 then took it for a new computer and lost its activation. Photoshop and Lightroom Classic stayed signed in when the serial changed in our test. Contributed by eriksimonic (#214, patch 0299).

## 0.8.8 - 2026-12-25

This is the first download since 0.8.6: 0.8.7 was tagged but never published, and everything listed under it is in here.

- **Lightroom Classic no longer freezes at every star rating.** With Photoshop installed, Lightroom reads Photoshop's version 72 times per rating, and Wine loaded the whole 260 MB program each time. On our laptop the window froze for up to 5 seconds per rating before, and under 0.1 seconds now. Contributed by eriksimonic (#209, patch 0286).
- **The mouse wheel scrolls Lightroom Classic's left panel** when the pointer is over a list such as Folders or Presets. Contributed by eriksimonic (#211, patch 0294).
- **No more magenta line across Lightroom Classic's buttons** at 150% scaling. Contributed by eriksimonic (#207, patch 0285).
- **Lightroom Classic's photo info stays at the photo's corner.** On some Wayland desktops, such as COSMIC, it sat in the middle of the window. It also hides while another program is in front. Contributed by eriksimonic (#208, patch 0295).
- **Lightroom Classic works better in native Wayland mode.** This only concerns you if you switched Wine to its Wayland driver yourself. The Masks panel is drawn completely, the Create New Mask menu opens in front of it, and maximizing takes one click on desktops with a panel. Contributed by eriksimonic (#210, patches 0287 to 0293).
- **First steps towards DxO PureRAW 6 (#212).** Windows' machine learning library can use the graphics card for it instead of the processor: Wine answers its question about graphics memory (contributed by eriksimonic, patch 0296) and no longer offers it Mesa's software renderer as a graphics card (patch 0297). A single program can now have its own environment settings (patch 0298). PureRAW does not work out of the box yet.

## 0.8.7 - 2026-12-24 (not published, included in 0.8.8)

- **Photoshop no longer freezes at a blank home screen when Windows fonts are missing (#197).** Its menu bar needs the font Segoe UI, and only the Flatpak brought a stand-in (Selawik, Microsoft's open font). Now every package does. If you installed LinDobe without Windows fonts, run `lindobe setup` once after updating; Photoshop's start warns you if the font is still missing. `lindobe setup --windows-fonts` now also replaces the stand-in with the real fonts.
- **Copy and paste works better in native Wayland mode.** This only concerns you if you switched Wine to its Wayland driver yourself. Pictures copied in Photoshop now arrive in Linux programs (patch 0279), and LinDobe uses the newer clipboard protocol, the only one KDE offers, so copied text gets through even when no app window has the focus (patch 0278). After copying in a Linux program, Photoshop now pastes that instead of its own earlier copy, because apps are told when you switch away (patch 0280).
- **Typing works better in native Wayland mode.** Accents typed with dead keys (á, ã, ô) work (patch 0283), Ctrl+Enter ends text editing in Photoshop (patch 0282), and switching to a Linux program no longer empties a field whose text was selected (patch 0281).
- **Open and Save dialogs accept paths with forward slashes.** Typing `C:/Pictures/photo.png` or `folder/photo.png` was refused as an invalid name (patch 0284).

## 0.8.6 - 2026-12-23

- **Clicks in other programs work while Lightroom is open (#198).** On desktops with window effects, such as KDE Plasma, Lightroom put an invisible window over the whole screen, and mouse clicks in every other program were lost until it was closed. This was a mistake in LinDobe 0.8.1 to 0.8.5: a hidden part inside Lightroom's window got a desktop window of its own. In a test, 0 of 10 clicks reached another program before and 10 of 10 now (patch 0277, corrects 0263).
- **The Open button opens folders (#181).** In file dialogs such as Illustrator's, selecting a folder and pressing Open did nothing; only a double-click worked (patch 0276).
- **Lightroom Classic shows photos taken upright.** In the Library grid and the filmstrip, photos turned by 90 or 270 degrees were cut off or empty, more so the further they were from the top left. Contributed by ZachFB-Studios (#196, patch 0275).

## 0.8.5 - 2026-12-23

- **Right-click menus open every time under GNOME (#181).** On GNOME, the default desktop of Ubuntu and Fedora, more than one in three right-clicks on Illustrator's tools seemed to do nothing. The menu did open, but GNOME reports "no active window" when such a menu takes the keyboard, Wine took that for a switch to another program, and Illustrator closed the menu within milliseconds. In a test, 14 of 36 right-clicks on tools opened nothing before, and none of 36 now. KDE and Cinnamon were not affected (patch 0273).
- **Photoshop's Adjustments panel shows the right previews.** Some of the small preset pictures had wrong colours, were half grey or stayed empty, different ones at each start. Photoshop loads them all at once, and Wine could give two of them the same temporary file, so they overwrote each other. Any app that loads several large progressive JPEGs at once could be hit (patch 0274).

## 0.8.4 - 2026-12-23

- **AI assistants can work in twelve Adobe apps.** `lindobe mcp setup`, then add `lindobe mcp serve` to Claude, Cursor or any other MCP client, and the assistant can open, build, edit and export in Photoshop, Illustrator, InDesign, Premiere, After Effects, Audition, Animate, Media Encoder, Bridge, Acrobat, Lightroom and Lightroom Classic. One native Linux program sits between them: it starts the app that is needed, translates file paths both ways, and shows the assistant a picture when an app waits in a dialog. Eight apps use community MCP servers (credited in docs/MCP.md); Media Encoder, Bridge, Acrobat and Lightroom had none that fitted, so LinDobe brings its own. Tested by making the material for a short film trailer from start to finish, each app doing its part.
- **See what the assistant does.** `lindobe mcp watch` lists every call live in a terminal: the app, what it does, how long it took, and the reason when it fails. Nothing leaves your computer for this; what your assistant sends to its own provider is up to that assistant.
- **Lightroom no longer freezes while it fills its thumbnails.** Several threads drew at once and Wine let them mix up the shared graphics context (patch 0272).
- **More of Windows for scripts and add-ons.** Scripts have standard input and output (0268), read and write text files in any charset (0269) and get the right error numbers (0270), and the Windows WebSocket library works instead of answering "not implemented" (0271). Some of the MCP parts need these, and other scripts and plug-ins can use them too.
- Known issue: the small preset previews in Photoshop's Adjustments panel can show wrong colours. This was already there before 0.8.4.

## 0.8.3 - 2026-12-22

- **Fast pen strokes in Photoshop keep their shape (#76).** Quick strokes and circles began and ended with straight lines and flat corners. Photoshop is busy for a moment each time the pen touches down, and in that moment Wine delivered nothing and then everything at once, all at one position; 0.8.2 made this more regular. The pen now has its own channel, every pen report keeps its own position, and none is dropped if Photoshop stalls. Checked with the reporter's own strokes, through OpenTabletDriver and an emulated tablet of the same model, with WinTab. One thing is left: the very first stroke after Photoshop starts can still overshoot.
- **No more half-second freezes while Wine saves its registry (#76).** Every 30 seconds, if anything had changed, Wine wrote its registry to disk, and until that was done every app stood still. With the Adobe apps installed that is over 60 MB and took about 0.6 seconds. It now happens in the background. This helps all apps, not only with a pen.
- **Setup no longer stops the first time a disk gets a drive letter.** Since 0.8.0, setup ended with "Setup stopped" right after it gave out the very first letter, and only finished on "Try again". In the Flatpak this could hit every new install, because Flatpak always shows the /mnt folder as if a disk were mounted there; LinDobe now recognises that and no longer makes a D: for it.

## 0.8.2 - 2026-12-22

- **Photoshop keeps up with quick pen strokes (#76).** Each report from a pen also moves the mouse pointer, and while the pen touched, Wine queued every one of those moves instead of merging them as it does for a mouse. With fast handwriting Photoshop fell behind, and a stroke finished appearing up to 0.9 s after the pen was lifted. Now it takes about 0.1 s, close to a mouse, with WinTab and with Windows Ink. Every point of the stroke is still delivered.
- **Acrobat's tooltips no longer stay on top of other apps (#145).** If a tooltip was showing when you switched to another app, it stayed above that app until you went back to Acrobat. Acrobat closes a tooltip when another window is under the pointer, but Wine only knew its own windows and kept answering that the pointer was still over Acrobat. Any app that watches the pointer this way gets the right answer now (patch 0265).
- **Setup says where the logs are (#145).** `lindobe setup` now prints the log folder, and the troubleshooting page lists the Flatpak's folders. A Flatpak first installed under the old name keeps its data, and so its logs, in the old folder.

## 0.8.1 - 2026-12-21

- **Illustrator no longer lags while Help > About is open (#165).** The About box is two see-through windows, and Wine cut them out with X shapes of about 17,000 small rectangles, one run per letter edge. KWin redoes the arithmetic over such a shape on every mouse move, so with About open it used a whole CPU core and everything felt slow. With a compositor running, Wine now hides those pixels through the window's alpha channel and keeps clicks passing through them with an input shape, which KWin handles at no cost: 0.3% CPU instead of 94% while the mouse moves. This applies to every app's see-through windows; without a compositor nothing changes (patch 0263).
- **Setup no longer stops with "File exists" (#177).** When LinDobe had been moved or reinstalled to another folder, setup found links to the old copies of Wine's Gecko and Mono installers in Wine's download cache, links that now pointed nowhere, and stopped. It now replaces them.
- **A clearer "What works" in the README (#175):** one table with each app, the versions tested and how well, and a note that untested doesn't mean broken.

## 0.8.0 - 2026-12-19

This version is installed by hand, as before (the new CCINSTALLER.flatpak, the package or the tarball). From here on, LinDobe offers new versions itself.

- **Your other disks get drive letters (#171).** A work partition (NTFS, exFAT, FAT32, ext4, a Mac disk: anything Linux mounts under /media, /run/media or /mnt) now appears in the Adobe apps' Open and Save dialogs as D:, E:, and so on. Before, it was only reachable through Z:\media\..., and people made the links by hand. New disks get a letter at the next app start; a disk that is unplugged keeps its letter for when it comes back. Letters made by you or in Wine settings are left alone. `lindobe drives` lists the letters, `lindobe drives off` stops adding them. Tested in Wine with a disk whose name has a space: listed, read and written from D:.
- **Wine settings in the LinDobe window (#171).** The apps page has a "Wine settings" row that opens winecfg for LinDobe's prefix (drives, audio, Windows version), the same as `lindobe winecfg`.
- **LinDobe updates itself (#171).** At most once a day the LinDobe window asks GitHub for the newest release. When there is one, a bar at the top offers it; **Update…** shows what is new and, once you agree, closes the Adobe apps (they may ask to save), downloads the release, checks it against the SHA-256 that GitHub lists, installs it the way LinDobe was installed, and restarts LinDobe. The Flatpak installs the new bundle (it now has Flatpak's permission to do that on the host); the Arch package and the tarball in /opt/lindobe ask for your password. A git checkout is shown the release page. In a terminal: `lindobe update`. Nothing else is sent or fetched; `LINDOBE_UPDATE_CHECK=0` turns the check off.

## 0.7.16 - 2026-12-18

- **Illustrator no longer crashes when you open Window > Info.** About one time in five, opening the Info panel closed Illustrator. While building the panel, Illustrator blurs a small image through Windows' GDI+ graphics library, and Wine had never implemented that blur: the call failed, the panel was left half-built, and Illustrator then crashed reading it. Wine now does the blur. Checked against Windows, where Info opened 13 times in 13 (patch 0262, tests/gdiplus/blurtest.c).
- **Opening a file in an app that is already running works with Wine's Wayland driver.** With the Wayland mode, double-clicking a file in the file manager while After Effects or Photoshop was open could close the running app and start it again. The launcher looked for the app's window through X11, where Wayland-mode windows don't appear, so it took the app for stuck. It now does that check only in X11 mode. Contributed by martirale (#166), with thanks to its author.

## 0.7.15 - 2026-12-18

- **Illustrator's menus work again.** Since 0.7.13, clicking an item in a menu or a right-click menu did nothing in some setups: Object > Expand Appearance, Release Clipping Mask, the Window menu's panels, and Help > About never opened (#165). The fix for Acrobat's tools strip in 0.7.13 also handed Illustrator's menus to the window manager as normal windows, and KWin then passed the focus back and forth between the menu and the main window, so the click was lost. Menus, drop-down lists and tooltips are now left out of that change. Acrobat's strip still stays with Acrobat (patch 0255).
- **Wine fixes from Neutron, contributed by Randy Northrup (#164), thank you.** Scheduled tasks can have time and boot triggers and keep their user and run level, as Adobe's background tasks set them up (patch 0259). A file's integrity label can be read and written (patch 0260). Compressed downloads through WinHTTP decode only what the app asked for and no longer leave a stale Content-Encoding header, so an app does not try to unpack a reply twice (patch 0261).

## 0.7.14 - 2026-12-15

- **The QR code on Adobe's sign-in page is centred.** Adobe's page puts it at the left edge under the heading; LinDobe now shows it in the middle of the window, and the link box below it is taller so the link sits in it comfortably (patch 0256).

## 0.7.13 - 2026-12-15

- **Wayland mode: in-between scales look like on a Mac.** With Wine's own Wayland driver (opt-in), on a desktop at 125%, 140% or 175% the apps now draw at the next 50% step (150% or 200%) and your desktop scales them down to its own size, as macOS does. Adobe's interface has layouts for 100%, 150% and 200%, and in-between scales cut text off in some dialogs; now every dialog gets a layout it was designed for, at the size you chose. The X11 mode (the default) is unchanged. `WINE_WAYLAND_SCALE_UP=0` turns it off (patch 0257).
- **The link on Adobe's QR code sign-in page is readable.** When the Creative Cloud installer or an app asks you to sign in with a QR code, the link below the code, for signing in from another browser, showed only the top half of its letters. Wine's built-in browser cut text boxes off at the inside edge of their padding, where Windows lets the text run into it (patch 0256).
- **The Flatpak now uses Intel and AMD graphics for rendering in After Effects and Premiere.** Without an NVIDIA card, both apps rendered on the CPU in the Flatpak: the sandbox's OpenCL loader found no driver, and Mesa's OpenCL driver, the only one for Intel and AMD there, is refused by Adobe. The Flatpak now includes the GPU makers' own OpenCL drivers, which Adobe accepts: Intel's compute-runtime 26.44 and AMD's ROCm 7.2.4 OpenCL (the same driver the Arch package uses with `rocm-opencl-runtime`). NVIDIA's comes with the Flatpak graphics extension as before. Tested on an Iris Xe: After Effects renders with Mercury GPU (OpenCL), and the frames match the CPU render exactly. The bundle grows to about 270 MB. AMD is waiting for a test on a Radeon card.
- **Acrobat's floating tools strip no longer stays on top of other apps.** With a PDF open, the strip of quick tools at the left of the page (select, comment, highlight) stayed above every other window on the desktop, even when another app was in front (#145). It now stays with Acrobat: other windows cover it, and it hides when Acrobat is minimized (patch 0255).
- **Starting an app that is not installed says so.** Before, nothing happened: Wine only wrote "failed to open" to a log. Now LinDobe shows a notification (or, in a terminal, a message) naming the app and how to install it. When an app's folder for a newer year is left behind by an uninstall, LinDobe now starts the year that is actually installed.
- **LinDobe no longer takes over other programs' menu entries.** It replaces the menu entries of LinDobe 0.6 and earlier, which were named `adobewine-*`. It treated every `adobewine-*` entry as its own, so starting LinDobe (the Flatpak, for instance) could turn the menu entries of another installation into its own, and the menu then opened an empty prefix. Only entries that really run an old LinDobe are replaced now.
- **The apps follow your desktop's scale when you change it.** Before, LinDobe read the scale only once, at setup: after switching your desktop from 140% to 150%, Adobe's apps stayed at 140%. They now pick up the new scale the next time they start (with all Adobe apps closed). A scale you chose yourself with `lindobe setup --dpi N` stays as it is; `lindobe setup --dpi auto` follows the desktop again. It also works in the Flatpak, which could not read the desktop's scale before.

## 0.7.12 - 2026-12-15

- **"Sign out of another device" works inside the app.** When your Adobe account is already active on two devices, Adobe asks you to sign out of one. Pressing Sign out on that page failed with "Sorry, our server is not responding", because Wine's built-in browser could not send the request Adobe uses to sign a device out. It now goes through, and Adobe answers "You activated this device successfully" (#149, patch 0253).
- **The buttons that close Adobe's licensing pages work.** "Continue", "Quit Illustrator" and the like did nothing on Adobe's sign-in and licensing pages; only the window's X closed them. These pages finish by moving to an Adobe address that tells the app they are done, and Wine ignored that kind of page change. Fixed in Wine's built-in browser (#149, patch 0254).

## 0.7.11 - 2026-12-14

- **A pen tablet that appears after the app has started now has pressure.** On Wayland desktops, the tablet's devices appear only when the first tablet shows up (OpenTabletDriver started after Photoshop, or the tablet plugged in later). Wine looked for tablets once, and Photoshop asks only once, at startup, so such a pen drew like a mouse, without pressure, until Photoshop was restarted. Now WinTab is ready on Wayland before any tablet appears, and a tablet that comes later (or is replugged on X11) is picked up at once: 6 of 6 test strokes taper with pressure, where every stroke was flat before. Mouse drawing is unchanged on machines without a tablet (patch 0251).
- **Photoshop no longer crashes now and then when quitting.** About one quit in 13 ended with Adobe's "Release has encountered a problem" crash dialog. Photoshop closes a thread pool while a background job is still using it, which Windows allows; Wine stopped the program there. Fixed in Wine's thread pool (patch 0252, tests/threadpool/closepool.c).
- **Logs keep Wine's error messages again.** The default `WINEDEBUG` setting meant to keep errors turned them all off by mistake, so a crash could leave nothing in the log. Logs now contain Wine's error lines (about 50 lines in a Photoshop session). The example in docs/TROUBLESHOOTING.md is fixed too (#146).

## 0.7.10 - 2026-12-13

- **Concept to Vector in Illustrator no longer freezes.** After generating, Concept to Vector runs Illustrator's new AI Image Trace, which draws through D3D12. Our D3D12 layer (vkd3d-proton) threw away GPU work that Illustrator had prepared but not yet run, when Illustrator let go of its command allocator first. The next GPU submit crashed, Illustrator began to shut down, and the shutdown hung, so the window froze near the end of "Generating" (the "1st Party WebView is destroyed" message in the log was a side effect). Image Trace with **Enhanced Presets** on did the same. Both now complete: enhanced Image Trace 3 of 3 (it crashed every time before), Concept to Vector with an own image, and Illustrator quits normally afterwards (#81, patches-deps/vkd3d-proton-3.0.1-keep-allocator-for-closed-lists.patch).

## 0.7.9 - 2026-12-11

- **The Flatpak now includes Node, so `lindobe mcp aftereffects` works there too.** Run `flatpak run --command=lindobe io.github.le_birnes.LinDobe mcp aftereffects setup`; it prints the command to give your AI assistant. The server runs in its own sandbox and hands aerender and After Effects' scripting calls to the sandbox that runs Wine. Setup no longer needs git: without it, it downloads the same pinned versions as archives. New: `lindobe mcp aftereffects serve`, the command AI clients start (any install). Also everywhere: a call with After Effects closed now fails at once instead of after a timeout, and aerender's log, which the assistant reads, no longer drowns in GPU-layer messages.

## 0.7.8 - 2026-12-11

- **After Effects can now be used by AI assistants (MCP).** `lindobe mcp aftereffects setup` connects After Effects to Claude, Cursor and other MCP clients. It runs two community projects, kumoproductions/mcp-aftereffects and a-y-ibrahim/after-effects-mcp, together as one server with one agent inside After Effects, so no panel has to stay open, and it handles the Linux and Windows paths between them. Tested in After Effects 2027: building comps, effects, audio-driven animation, frame renders and aerender. See [After Effects and AI assistants](docs/AFTER-EFFECTS-MCP.md).

## 0.7.7 - 2026-12-11

- **No more black box when right-clicking a document tab in Photoshop.** The fix for black menus in 0.6.4 kept a new menu hidden until it was drawn, but on Wayland desktops the screen could still show it one frame too early, as a black box, before its picture arrived. This happened mostly with the tab menu (Close, Close All…) on a busy or slower machine. Menus now stay hidden one screen refresh longer (about 25 ms, not noticeable), and the black box is gone: 0 black in 50 openings, against 17 in 30 before (#64, patch 0250).

## 0.7.6 - 2026-12-11

- **Clearer errors from Adobe's updater, and no error pages saved as downloads.** When a download fails, Windows' download service (BITS) explains why, for example "HTTP status 404: The requested URL does not exist on the server." Wine didn't, so Adobe's updater logged only an error code (#116). Wine now gives the same texts as Windows. Wine also counted some failed downloads as successful (for example "403 Forbidden" or "500 Internal Server Error") and kept the server's error page as the downloaded file; every HTTP error now fails the download, as on Windows (patch 0249).
- **Setup no longer stops with "mv: cannot stat '...tar.gz.part'".** On first start setup begins by itself after 4 seconds; clicking Set up in that time started a second setup beside it, and the two downloads of the graphics layers broke each other. The hub now starts setup once, and setup and its downloads run one at a time: a second one waits for the first (#130).
- **A data folder that doesn't exist yet no longer stops LinDobe from opening.** With `LINDOBE_HOME` set to a new folder more than one level deep, the free-space check failed and the window didn't open; it now measures the nearest existing folder above it (#129).

## 0.7.5 - 2026-12-11

- **Acrobat updates itself again.** Adobe's updater couldn't download updates ("BITS" error 140300, patch 0247), and once it had an update it ran for over 20 minutes and gave up without installing it (patch 0248). Now it downloads and installs Acrobat updates on its own, like on Windows: 26.002 to 26.003 in about 3 minutes here (#116, #63).

## 0.7.4 - 2026-12-11

- **Faster locking: After Effects' Face Tracking about 20% faster.** Face Tracking (Detailed Features) spent about half of its time in Wine's locks. Taking and releasing a lock that nobody else is waiting for now costs about a third of what it did, close to Windows (patch 0246, #101). Any app that locks very often gains too. Measured: a 10-second 1280x720 clip took 158 s and now 131 s (first run after starting After Effects).

## 0.7.3 - 2026-12-11

- **Acrobat's smaller updates install too.** Besides full updates, Adobe's updater downloads small "incremental" updates made on top of the last full one (`AcrobatDCx64Upd…_incr.msp`). Those reported success and changed no file: Wine dropped the full update they build on, and then counted their files inside the full update's range, so every file change was skipped. Both are fixed (patch 0244, #116). Tested with 26.003.22110 updated to 26.003.22210 on an install without Acrobat's setup files, as Creative Cloud leaves it.
- **Acrobat: no black strips in the dimmed window.** Behind "What's new" and similar dialogs, Acrobat shows a darkened copy of its window. Wine's scroll bars drew nothing into such a copy, so it had black strips where Acrobat's scroll bars are. They now draw themselves, as on Windows (patch 0245, #63). Patch 0243 from 0.7.2 stays: it fixes the same kind of strips on desktops without a compositor.
- **Flatpak: `lindobe` commands no longer wait forever** when the sandbox that runs Wine has gone but a Wine process still holds its request pipe. Wine processes no longer keep that pipe open, and a request nobody reads gives up after 30 seconds and says to run `flatpak kill` (#63).
- Docs: after moving to the new Flatpak ID, permissions changed with `flatpak override` have to be set again for `io.github.le_birnes.LinDobe` ([INSTALL.md](docs/INSTALL.md#coming-from-lindobe-06-or-earlier)).

## 0.7.2 - 2026-12-10

- **Desktops without a compositor: no black strips over see-through windows.** Windows that are partly transparent (Acrobat's dimmed window behind "What's new", menu shadows) were drawn with their faint parts solid black when the desktop runs no compositor, because X can't blend them there. Those faint parts are now left out (patch 0243, #63). Desktops with a compositor (KDE, GNOME, most Wayland sessions) are unchanged.

## 0.7.1 - 2026-12-10

- **Acrobat updates install.** Adobe's Acrobat updates reported success but changed no file, so Acrobat stayed at the version it was installed with. Each Acrobat update replaces the earlier ones and is made against the original installation; Wine applied the earlier update first, and the new one no longer matched. Wine now leaves replaced updates out, and when a file on disk is not the one an update expects, it updates the original copy from Acrobat's setup files instead (patch 0242). Tested with the 26.003.22210 update on 26.002.22031.
- **Acrobat: no more error at every close.** Each normal exit of Acrobat ended with "Assertion failed: !context->ref" in the log and exit code 3. Acrobat closes a certificate store at exit while it still holds certificates from it; Wine freed them anyway and then stopped at its own check. The store is now kept until the last certificate is released (patch 0241, #63).

## 0.7.0 - 2026-12-10

- **The last AdobeWine names are now LinDobe.** The command is `lindobe` (`adobewine` still works), the Arch packages are `lindobe` and `lindobe-bin` (they replace `adobewine` and `adobewine-bin`), the Flatpak is `io.github.le_birnes.LinDobe`, the data folder is `~/.local/share/lindobe`, the install folder `/opt/lindobe`, and the variables are `LINDOBE_*`. Nothing has to be set up again: the prefix, the installed Adobe apps and the sign-in stay. The data folder is moved in place on first start (a link stays at the old path), the Flatpak uses the old app's data where it is, the `ADOBEWINE_*` variables and `~/.config/adobewine/config` are still read, and menu entries are rewritten under the new names. Upgrade steps for each kind of install: [INSTALL.md](docs/INSTALL.md#coming-from-lindobe-06-or-earlier).
- **DXVK: a failed thread join no longer ends the app.** After Effects ended once in about 60 test runs with "Joining thread failed". DXVK's thread handles are now protected from stray closes, and a failed join is logged instead of aborting. The cause is not proven; this is defensive.

## 0.6.13 - 2026-12-10

- **Acrobat: dialogs no longer hide under the dimmed window.** For some modal dialogs ("What's new" among them) Acrobat first dims its main window with a borderless overlay. The overlay was always kept on top, so the dialog was drawn underneath it and Acrobat seemed stuck. It now stacks like a normal window and the dialog shows above it (patch 0239, #63).
- **After Effects: video memory no longer grows with every panel layout change.** Wine's Direct2D kept old drawing surfaces alive (with their 8x antialiasing copies), about 70 MB per layout change, never given back; in long sessions a floating panel could turn black. After the first change it now stays flat (patch 0240). DXVK also kept every resized swap-chain image alive (an upstream DXVK 3.1.1 bug); that is fixed too.
- **After Effects: no more freeze after a GPU error.** When the GPU device is lost (seen after a workspace reset), After Effects froze instead of reporting the error. It now shows its own GPU error and offers to save the project, as on Windows (DXVK patch).
- **After Effects: windows dragged past the left or top screen edge** no longer freeze and crash the app (patch 0236, an upstream Wine bug); **Save As** starts with the suggested name selected, so typing replaces it (0237); a new panel no longer sometimes fails its first GPU surface query on NVIDIA (0238).
- **Apps close completely.** Adobe's background helpers (AdobeIPCBroker and others) kept Wine running after the last app closed, and in Flatpak the whole sandbox. The launcher now ends them once only they are left; a Creative Cloud window or update keeps everything running as before.
- **Wayland mode: floating panels sit where Windows puts them,** as popups of the main window, so a layer drag over the canvas no longer stops at a panel's invisible position and a dragged panel keeps up with the pointer (patch 0235, contributed by ZachFB-Studios in #100, thank you).
- `adobewine setup` notes fractional UI scales, where some Adobe dialogs cut off their last line (an Adobe bug, #103).

## 0.6.12 - 2026-12-07

- **Wayland mode: Photoshop shows the document you switched to.** After Edit Contents on a smart object, or Ctrl+Tab between documents, the canvas could keep showing the other document (or go black), because Photoshop releases a document view's GPU surface before hiding it and that surface stayed on screen. Hidden views are now hidden on screen too (patch 0233, contributed by ZachFB-Studios in #95).
- **Wayland mode: less work each time windows are restacked.** The window tree is listed in a few Wine server requests instead of one per window (about two thousand for Photoshop's main window), so selecting layers and switching documents is lighter on the Wine server (patch 0234, contributed by ZachFB-Studios in #95).
- The default X11 mode is unchanged.

## 0.6.11 - 2026-12-07

- **Wayland mode: Ctrl+Alt shortcuts no longer type a symbol.** Most Linux keyboard layouts (Brazilian, German, French and others) put a symbol on almost every letter with AltGr, and Wayland mode treated Ctrl+Alt like AltGr. So Photoshop's Ctrl+Alt+I opened Image Size and also typed "→" over the Width value, leaving the field empty; Esc then gave "Invalid numeric entry". Alt+letter shortcuts for menus (Alt+F for File) did nothing for the same reason. Only the AltGr key types those symbols now, as in the default X11 mode (patch 0232).

## 0.6.10 - 2026-12-07

- **Faster app starts and fewer Wine server round trips, on X11 and Wayland.** Font files, file attributes and directory listings are looked up once instead of over and over, all threads' TLS blocks come from one server request, unchanged window shapes and Vulkan surface queries are skipped, and the module list of the app itself is read directly. On the contributor's machine (apps on mergerfs) After Effects started in 20.5 s instead of 45.7 s, Illustrator in 15.5 s instead of 27.7 s and Photoshop in 18.5 s instead of 29.2 s; on our laptop's local SSD the gain is 2-5%. After Effects no longer shows a stretched frame when a panel resizes between frames. Patches 0220-0227, contributed by ZachFB-Studios in #92, thank you.
- **Wayland mode: floating Photoshop and Illustrator panels are windows of their own** and stay above the main window, and Photoshop builds its panels much faster (the first text layer selection: 8.8 s to 0.4 s). On Hyprland a floating panel can now be dragged by its tab bar; on KDE Plasma it still can't. Patches 0228-0230 contributed by ZachFB-Studios in #92; 0231 keeps the panel above the main window on KDE Plasma.
- This release changes Wine's server protocol: close every LinDobe app before you update.

## 0.6.9 - 2026-12-07

- **Experimental: Adobe apps on Wine's own Wayland driver.** By default LinDobe runs Wine through XWayland, and that does not change. Wine's native Wayland driver can now be turned on, and Photoshop, Illustrator, After Effects and Acrobat work there: panels, menus, dialogs and their text fields, the Open dialog, and drag and drop from a file manager. Before, After Effects' panels were black, Photoshop's main window could stay blank and its New Document dialog never appeared, and clicks could land in the wrong place. Tested on Hyprland by the contributor and on KDE Plasma 6 by us. Known limits: pen tablets don't draw (the Wayland driver has no tablet input, and WinTab needs X11), Illustrator's AI Assistant panel stays empty, Acrobat's first-run tour bubble is invisible (Esc closes it), and a floating Photoshop panel can't be dragged by its title bar. How to turn it on: [COMPATIBILITY.md](docs/COMPATIBILITY.md); `adobewine setup` keeps the choice. Patches 0215-0219, contributed by ZachFB-Studios in #88, thank you.

## 0.6.8 - 2026-12-05

- **After Effects panels appear together when the layout changes.** After Effects draws each panel through its own Direct3D swap chain, and all of them are presented from one thread. Under Wine's X11 driver every panel's present waited for its window copy and its vsync sleep, so each panel waited for the one before: opening a panel, collapsing a stack or switching workspaces showed the panels one after another, top to bottom. Those copies are now scheduled instead of waited for, and the panels share one refresh clock. On the contributor's machine (Hyprland) a layout change's panels finished drawing about 3 times sooner (1.5 s to 0.5 s); on our KDE test laptop workspace switches settled about 8% sooner. Repeated redraw requests and unchanged cursor changes no longer go to the Wine server (in After Effects about 4 times and over 100 times fewer). Patches 0211-0214, contributed by ZachFB-Studios in #84, thank you.

- **After Effects: one bad glyph position no longer blanks a whole line of text.** The 0.6.6 crash fix skipped glyphs with impossible positions, but a position just inside the valid range could still overflow once the glyph's size was added, and then the whole text run was refused. Such glyphs are now skipped on their own. Patch 0210, contributed by martirale in #85, thank you.

## 0.6.7 - 2026-12-05

- **Photoshop no longer freezes for seconds between pen strokes.** While a pen hovers over the canvas, it reports every movement, hundreds of times a second. Under Wine each report became two messages for Photoshop, and they were never merged the way plain mouse moves are. Photoshop fell behind, and the next stroke drew nothing until it had caught up: the faster the tablet and the longer the hover, the longer the freeze (#76, XP-Pen with OpenTabletDriver). Hover movements are now merged as on Windows; every point of a stroke still arrives. Tested with an emulated OpenTabletDriver tablet: after 4 seconds of hovering at 1000 reports a second Photoshop needed 10 more seconds to catch up, now none, with both WinTab and Windows Ink. Patch 0198.

- **Photoshop dialogs open much faster.** Opening Layer Style took 1.3 to 2.2 s, now about 0.4 s. Photoshop's message hooks, window properties, window stacking and redraws each asked the Wine server far more often than needed; those answers are now cached or skipped when nothing changed (about 7 times fewer server requests in a dialog). Patches 0199-0207, contributed by ZachFB-Studios in #77, thank you.

- **No more frosted grey boxes behind Photoshop's drag readout** on compositors that blur behind transparent windows (Hyprland), and Hyprland no longer gives keyboard focus to that readout or to tooltips. Patches 0208-0209, contributed by ZachFB-Studios in #77.

## 0.6.6 - 2026-12-04

- **After Effects no longer crashes when you scrub a nested composition built from a layered PSD.** A text layer could report a glyph position hundreds of millions of pixels off the canvas, and After Effects crashed on its display thread while drawing it. Glyphs with impossible positions are now skipped, and texture sizes that would overflow are refused. Tested in two After Effects 2027 sessions on the composition that crashed before. Patch 0196, contributed by martirale in #78, thank you.

- **Photoshop's WinTab pen input does far less wasted work.** With WinTab, Photoshop asks "any new pen packets?" and "how big is the largest record?" in a tight loop while you draw. Under Wine each of those questions went through the graphics driver: about 85,000 driver calls in one stroke, now 15. The log no longer fills with hundreds of thousands of `Return proper size` lines. Pressure works as before. This does not fix the stroke lag reported in #76 yet; that is still being investigated. Patch 0197.

## 0.6.5 - 2026-12-03

- **Flatpak: all apps of a prefix now run in one sandbox.** Every menu entry and every `adobewine` command started a new Flatpak sandbox, but they all shared one Wine server, and Wine addresses its threads by process numbers that differ from sandbox to sandbox. Opening an app while another sandbox ran Wine could stop that Wine server or leave it stuck: After Effects started a second time hung, and other apps froze (#63). The first sandbox that starts Wine now hosts the prefix; later commands (apps, `run`, `winecfg`, `regedit`, `off`) are handed to it and their output and exit code come back. Tested: After Effects closed and started again from a new sandbox opens in 12 s (before: Wine stopped and it hung); Notepad started from a second sandbox runs beside Acrobat; `off` from a third sandbox stops everything in 2 s.

- **After Effects Advanced 3D works in the Flatpak on NVIDIA.** Inside the Flatpak the Vulkan loader found every graphics driver twice, so Wine registered each GPU twice under new IDs (LUIDs). CUDA then picked a different copy of the NVIDIA GPU than Direct3D, and After Effects said Advanced 3D is not supported by the current hardware (#69). The launcher now reads the Vulkan drivers from one folder only (unless you set `VK_DRIVER_FILES` yourself). Tested on an RTX 4070 with a prefix that already had the duplicates: CUDA and Direct3D agree again, and Advanced 3D can be selected.

- **`adobewine off` really stops Wine in the Flatpak, and no longer hangs.** Each `adobewine` command runs in its own sandbox, and from a second sandbox `wineserver -k` could not reach the running Wine server, so `off` did nothing while saying everything had stopped; the next launch then started a second Wine on the same prefix (#63). Patch 0195 lets `wineserver -k` reach the server from any sandbox, and `off` now uses it. When Wine is stuck (for example after an app's exit took Wine's services down), `off` used to wait for minutes; every Wine command it runs now has a time limit, and if Wine does not answer it is stopped at once. `off` checks that Wine has really gone and says so if it has not.

- **Illustrator no longer keeps a CPU core busy in documents with many clipping groups.** With the Layers panel open, Illustrator tested thousands of hair-thin rectangles against its visible area, and each test rebuilt the whole clip region. On a document with 3,000 clip groups the idle UI thread sat at 69% CPU; now 2%. The answers match Windows 10 exactly (checked there by the contributor). Patches 0190-0194, contributed by ZachFB-Studios in #68, thank you.

## 0.6.4 - 2026-12-01

- **Photoshop menus no longer flash black when you move along the menu bar.** Each menu was shown before Photoshop had drawn it, and a new window starts out black. Menus now stay invisible until their first frame is drawn (or for at most 150 ms; set `WINE_POPUP_VEIL=0` to turn this off). Measured on an Intel Iris Xe: 79 of 118 menus flashed black before, none after. Patch 0189, for #64 (please tell us if it helps on your machine).

- **Photoshop no longer freezes with a black canvas after opening documents (NVIDIA).** Vulkan presentation and another thread could wait on each other through the X connection; Photoshop then hung with a black or frozen canvas and a greyed Layers panel. Vulkan windows now use their own X connection. An hour-long loop of document opens ran without a hang (before: a hang after about 250 opens). Patch 0188.

- **After Effects: docked panels no longer leave black boxes over the menu bar, and Help works.** Window handles from a later generation stopped matching, so docked panels kept separate windows that covered the menus (patch 0187). Every Help item said "Unable to display online help"; Help > After Effects Help now opens the page in the browser (patch 0186).

- **Premiere's Production panel follows its folder, and Premiere no longer hangs when its GPU memory is full.** Projects added to a Production folder now appear and Refresh All Projects works (patches 0184 and 0185: folder change notifications, including folders that already existed). A missing C++ runtime function killed a thread when video memory ran out, and Premiere hung (patch 0183).

- **Audition: effect dialogs no longer freeze, Loudness Radar opens, and panels stay drawn after workspace changes.** A DXVK race froze effect dialogs (backport of upstream DXVK 0847af33b7: 207 of 207 dialogs in one session). The Loudness Radar Meter grew to 12 GB of memory and was killed: flipped glyphs came back 65535 times as tall (patch 0181). Panels went black after many workspace changes because closed panels kept their video memory (patch 0182: 278 MB per change before, 182 MB after).

## 0.6.3 - 2026-11-16

- **Lightroom (desktop, not Classic) starts normally.** Every start showed "(unknown C++ exception)", then "can only init the Organize Module once", and the window stayed blank with raw command names in the menus. Lightroom asks Windows whether an optional feature (haptics) exists; Wine answered "not implemented" instead of yes or no, and Lightroom treated that as fatal. Patch 0180 makes these questions answer. Found and traced in #56, thank you. Test: tests/winrt/apiinfo.c.

## 0.6.2 - 2026-11-14

- **After Effects offers Advanced 3D on Intel and AMD graphics.** It said "Advanced 3D is not supported by the current hardware" and kept Classic 3D, because Wine's OpenCL could not share Direct3D 11 resources, which After Effects needs when it has no CUDA. Patches 0178 and 0179, from the Neutron project (thank you), replace our 0127. Checked on an Intel Iris Xe: Advanced 3D is accepted and draws in the viewer and in rendered frames; Premiere is unchanged. NVIDIA is unaffected.

- **Fixes ported from Neutron** (patches 0150-0177, credited in each patch, thank you): Acrobat's paragraph properties and readable comment text, Photoshop combo lists that no longer pick an item on the press that opens them (Color Settings), Bridge font links and menu shortcut columns, a Lightroom crash from file descriptors past 1024, menu and dark-palette readability, MSI rollback and product enumeration, WinINet redirects and timeouts, the WMI asynchronous sink server (unsecapp), and more. Acrobat, Photoshop, Illustrator and Bridge test suites pass.

- **Mister Horse Product Manager draws its tabs correctly, and Adobe UPIA can install Premiere UXP plugins.** Patches 0148 and 0149. Contributed by martirale in #52.

## 0.6.1 - 2026-11-13

- **Lightroom Classic's What's New videos play.** They showed "Unable to play this video. It requires a component that isn't available for this computer". Lightroom looks for Windows' media classes (MediaSource, AdaptiveMediaSource) before it plays them with its own player; Wine now has them, along with a working MediaPlayer for other apps. Patch 0147, plus a DXVK patch that adds `CreateDirect3D11SurfaceFromDXGISurface`, which Lightroom imports. Test: tests/mf/mfwinrt.c. Checked in the other 2027 apps (Home screens, What's New, Learn, After Effects' Cineware): none of them use these classes, and all still work.

## 0.6.0 - 2026-11-13

- **After Effects 2027 starts reliably.** It crashed at most starts: while After Effects changes the language settings from several threads during startup, Wine's number reading (strtod, sscanf) could use settings another thread had just freed. Patch 0146.

- **Photoshop 2027's What's New videos play.** They stayed blank, and once playing, the 854-pixel-wide video was sheared with a colour ghost. Patches 0144 and 0145.

- **Native Adobe projects are recognized by the file manager.** `adobewine launchers` now registers MIME extension rules and handlers for After Effects, Premiere Pro, Audition sessions, InDesign, InCopy, Animate and Lightroom Classic, plus missing Photoshop and Illustrator native extensions. Existing default-application preferences are preserved. Rerun `adobewine launchers` after updating; no Wine rebuild is needed. See [file associations](docs/FILE-ASSOCIATIONS.md).

- **Illustrator no longer freezes when a dropped file opens a dialog.** Dragging an .ai file with missing fonts from the file manager into Illustrator showed the "Missing Fonts" dialog, but it took no clicks or keys and Illustrator used a full CPU core until killed. Wine handled no X events while the drop was being delivered, so a dialog opened during the drop never got any input. Patch 0143. Contributed by ZachFB-Studios in #43.

- **Photoshop's Type Context Bar shows the font and size again, and its font picker selects the row under the cursor.** Patches 0141 and 0142. Contributed by martirale in #42.

- **Photoshop's panels no longer get an extra shadow outline or stop responding after a focus switch** (Hyprland/XWayland), while the Smart Guides fix from 0138 stays. Patch 0140. Contributed by martirale in #41.

- **Files dragged in from the file manager import into After Effects.** Dropping images on the Project panel or the Composition viewer did nothing unless the drag happened to enter over the Project panel: during a drag, Wine reported a stale mouse position, and After Effects uses the mouse position to decide where a drop lands. Wine now reports the drag's position while a drag is in progress. Patch 0139. Contributed by ZachFB-Studios in #39.

- **A file opened from the file manager reaches an Adobe app that is already running at once.** The launcher used to wait 10 seconds first; now only a leftover process without a window gets that wait. Contributed by martirale in #37.

- **Group boxes are no longer black inside.** Since patch 0131, every themed group box, such as the ones in Lightroom Classic's Preferences, showed a solid black interior. Patch 0137. Contributed by eriksimonic in #36.

- **Mister Horse's Animation Composer works in After Effects, and the Composition viewer no longer flashes.** Mister Horse Product Manager no longer hangs while opening a window (patch 0134), Animation Composer loads instead of stopping After Effects at startup (0135), and the viewer no longer turns into a flat grey rectangle while you move the mouse or scrub (0136; it also happened without the plugin, #34). `adobewine setup` and `adobewine launchers` now configure Product Manager and its browser sign-in link (#37). Contributed by martirale in #33 and #37.

- **The 0.5.5 Arch package and tarball run on every x86-64 CPU again.** They were built with the build machine's own CPU options, and two of Wine's modules used instructions (GFNI) that CPUs such as AMD's Ryzen 5000 series don't have, so Wine could crash there. Both files on the 0.5.5 release are rebuilt for any x86-64 CPU (the Flatpak was not affected), `adobewine-bin` is now 0.5.5-2, and the release script now refuses a build with such instructions.

- **Audition no longer freezes after a long session on NVIDIA.** After an hour or so of work, Audition could stop responding at a dialog, often a Save As. Audition keeps a drawing surface for every panel it has shown, about 250 in a long session, and NVIDIA's Linux driver refuses the 253rd (Windows has no such limit). Audition also keeps the surfaces of panels it has closed, and on NVIDIA such a surface can crash the GPU device later on. Our DXVK now gives up the surfaces of closed panels at once, and of panels that are not on screen past 192, and makes them again when a panel comes back. The full Audition test suite now passes four times in a row in one session, 80 of 80; before, the third round failed. Comes with `scripts/build-gpu-deps.sh` (the AUR package runs it); rerun `adobewine setup` after updating.

- **Bridge opens files in Photoshop.** Select a PSD in Bridge and press Enter: it opens in Photoshop, and after you save there Bridge shows the updated thumbnail. Tested 3 of 3.

- **Tooltips no longer get stuck on screen in Photoshop and Illustrator.** Some tooltips stayed visible after the pointer moved away, most noticeably on Hyprland (#29). Patch 0133, checked against Windows 11. Contributed by martirale in #31.

- **One app list for the command line, the desktop menu and the Hub.** InCopy now has an `adobewine incopy` command and a menu entry, and the Hub lists InCopy and Animate when they are installed. Contributed by martirale in #32.

- **Pen pressure in Photoshop without editing a settings file.** `adobewine photoshop` now adds `UseSystemStylus 0` to Photoshop's PSUserConfig.txt (unless you have your own line), so Photoshop reads the pen through WinTab, which carries pressure under Wine, instead of Windows Ink. From Neutron's launcher, where it was measured on a Cintiq 22HD; thanks to the Neutron project.

- **Lightroom Classic and Bridge send photos to Photoshop as layers and Smart Objects.** In Lightroom, Photo > Edit In > Open as Smart Object in Photoshop and Open as Layers in Photoshop work, and in Bridge, Tools > Photoshop > Load Files into Photoshop Layers builds one document with a layer per file. Tested 3 of 3 times each.

- **Lightroom Classic no longer crashes on Open as Layers in Photoshop.** Photo > Edit In > Open as Layers in Photoshop ended in an "Assertion failed" message and Adobe's error report. Lightroom fills a shape made of several outlines, one left open, and Wine's filling code only closed the last one. Patch 0132.

- **Lightroom Classic's Edit in Photoshop works, and its dialog shows its choices.** Photo > Edit In > Edit in Adobe Photoshop (Ctrl+E) opens the photo in Photoshop, and after you save there Lightroom adds the edited copy and shows the change. The "Edit Photo with Adobe Photoshop" dialog used to show only grey descriptions, with no buttons to pick "Edit a Copy with Lightroom Adjustments", "Edit a Copy" or "Edit Original". Lightroom gives back the drawing surface the buttons hand it while they draw. On Windows the buttons draw into a private buffer, so nothing is lost; Wine handed over the buttons' own surface. Wine now draws themed buttons through a buffer too, checked against Windows 11. Patch 0131. Tested 3 of 3.

- **Photoshop and Illustrator files placed in InDesign round-trip with Edit Original.** Select the placed image, choose Edit > Edit Original, change it in Photoshop or Illustrator and save, and InDesign updates the link and shows the change when you switch back. Tested 3 of 3 times each.

- **Edit in Adobe Audition works from Premiere.** Edit > Edit in Adobe Audition > Clip extracts the audio, opens it in Audition, and after you change and save it there, Premiere's clip plays the new version. Tested 3 of 3. Like on Windows, Premiere lets go of its media files when you switch to another app, so Audition can save over them.

- **Premiere's time rulers show every marker and time number again.** With GPU-accelerated UI, the Timeline, Source and Program monitor rulers only showed the rightmost marker and time number, and the ticks disappeared when Time Ruler Numbers was on (#28). Premiere draws each ruler item separately onto one image, and Wine started each drawing from a blank image, erasing the ones before. Patch 0130 keeps what is already there.

- **Premiere's Save project dialog no longer has lines through it.** Wine drew a full-height line at the right edge of each round button (Save, Don't Save, Cancel). The buttons' outlines have a side line a few millionths of a unit long that runs backwards, and Wine turned that into a long spike. Patch 0129 skips lines that short.

- **Illustrator art round-trips with Premiere and After Effects.** An .ai file placed in a Premiere timeline opens in Illustrator with Edit > Edit Original (Ctrl+E), and Premiere shows the change after you save it in Illustrator. The same works from an After Effects comp, and a Photoshop file in an After Effects comp opens in Photoshop with Ctrl+E the same way. After Effects comps also render in Media Encoder through Composition > Add to Adobe Media Encoder Queue. Tested 3 of 3 times each.
- **Animate works.** Animate 2024 installs from Creative Cloud and passes its first tests: drawing, a shape tween, File > Export > Export Video/Media (rendered by Media Encoder), and publishing to SWF and HTML5 Canvas. `adobewine animate` starts it and `adobewine launchers` adds it to the menu. On the first start the Home screen can stay empty until you press Ctrl+N and answer "New to Animate?".
- **Premiere can use Intel graphics.** On Intel GPUs Premiere said "Hardware out of date" and rendered everything on the CPU. Three things were missing under Wine: Intel's driver counter that tells Premiere the GPU generation (added to DXVK, `scripts/build-gpu-deps.sh`), the OpenCL call that finds the GPU behind a Direct3D 11 device (patch 0127), and correct GPU details in DXCore, which named every GPU an "Intel HD Graphics 4000" (patch 0128). On an Iris Xe laptop, Premiere now picks "Mercury Playback Engine GPU Acceleration (OpenCL)" and its tests pass 7/7. You need Intel's OpenCL driver (`intel-compute-runtime` on Arch, `intel-opencl` on Fedora, `intel-opencl-icd` on Ubuntu). Rerun `adobewine setup` after updating.
- **A warning when the graphics card is nearly full.** On Linux, NVIDIA's driver refuses video memory it doesn't have, where Windows would move other things out of the way. Premiere alone grows to about 5 GB, and Media Encoder keeps over 1 GB after an export, so on an 8 GB card Premiere's panels can come up blank or out of date and exports can fail with a GPU render error. `adobewine premiere`, `aftereffects` and `encoder` now say when less than 3 GB is free and which programs hold it, and after Premiere closes they tell you if panels failed for that reason.
- **Right app icons in the application menu.** `adobewine launchers` picked tool or document icons for several apps (Photoshop got "ADJUST", After Effects "GENERAL", InDesign the InCopy logo) and lost transparency for others. It now uses each app's default icon at full size with transparent corners; tested here on twelve apps. Contributed by martirale in #27.
- **Arch install instructions download the package first.** `pacman -U` with a web address fails because it asks for a signature file the release doesn't have; download, then install the file.
- **Hyprland: no more dark boxes around Photoshop's floating labels.** HUD readouts, smart-guide labels, tooltips and the splash showed large black boxes there. Patch 0108 by chikasimp (#23).
- **Panels and dialogs no longer keep showing an old picture.** After Effects dialogs such as the overwrite prompt often came up as a black box, and Premiere's Essential Sound panel often stayed on its old view after a click (choosing Music didn't show the Ducking section), until you moved the mouse over them. Wine copied a panel's new frame to the screen a moment too early and got the previous one; it now copies sparse frames a second time (patch 0126). Patch 0125 also repaints a new window once just after it appears (`WINE_SHOW_REDRAW=0` turns that off).
- **Faster interface drawing, from nvb-uy's fork.** Sixteen Wine fixes by nvb-uy (PhotoshopWine), patches 0109-0124: GDI+ drawing is faster with identical pixels (Photoshop's top-30 scripted tasks took 48 s instead of 77 s here), text widths match what is drawn so message boxes stop cutting off letters, file dialog buttons fit their label, windows without an icon show the app's icon, tray icons have names, and no Wine window pops up while the prefix updates. Thanks, nvb-uy!
- `adobewine report` shows the NVIDIA driver inside the Flatpak too (it used to say "none" there), and lists the Flatpak's GL extensions, whose NVIDIA one has to match the system driver (#26).

## 0.5.5 - 2026-11-01

- **AdobeWine is now LinDobe**, an Adobe adapter for Wine on Linux. It's an independent project, not made by or
  affiliated with Adobe. The repository moved to `le-birnes/LinDobe`, and old links redirect. The `adobewine` command,
  package names, Flatpak ID and data folders stay as they are for now, so existing installs and the 0.5.4 steps keep
  working.
- **Premiere on AMD no longer needs a manual setting for black frames.** LinDobe now sets the compile option AMD's
  OpenCL needs, found by the reporter in #15. Without AMD's driver, the launcher points you to it, and
  `adobewine report` now lists the OpenCL drivers.
- **Tested on Intel graphics.** On an Iris Xe laptop GPU, with NVIDIA switched off: Photoshop's 30 most-used functions
  gave the same results as on NVIDIA, and Premiere's 24 scripted functions exported correctly. Premiere rejects this GPU
  ("Hardware out of date") and renders on the CPU there, so it's slower.
- Patch 0097's notes no longer call it clean-room. They now describe how it was made, including that its specification
  came from a study that decompiled Windows' mspatcha.dll.

## 0.5.4 - 2026-11-01

- **The Flatpak no longer looks like a different computer to Adobe.** Wine read the machine ID from a file Flatpak
  sandboxes don't have, so it reported a placeholder, and Adobe counted the Flatpak as a new device. That could use up
  one of your two device slots and open the "too many devices" page. Wine now uses `/etc/machine-id`, so the Flatpak and
  a native install on the same computer report the same machine (0107). If you already activated Adobe in the Flatpak,
  it will count as a new device once after this update.

## 0.5.3 - 2026-11-01

- **Adobe's "too many devices" page now draws.** It was blank, which left you stuck when Adobe asked you to sign out of
  a device. Wine's browser engine lacked `createTreeWalker` and `NodeFilter` (0105), and cut long sign-in URLs at 2084
  characters and read stray memory after them (0105). The X on the window closes the app. The page's "Quit" button
  does nothing yet.
- Emoji and other characters outside the basic Unicode range no longer make `encodeURIComponent` fail in Wine's
  script engine (0106).

## 0.5.2 - 2026-10-31

- **Flatpak: apps that need Microsoft's Visual C++ runtime now start.** The Flatpak's space-saving links made
  Microsoft's redistributable fail, so Lightroom stopped at once with "mfc140u.dll not found". Updating repairs
  existing setups; after updating, open Creative Cloud and install or update an app so it can run the
  redistributable again.
- **Blank licensing window fixed for good:** Adobe's Chromium licensing window draws nothing under Wine, and `fix-signin` looked in the wrong folder. The launcher now switches to the working one at every start, because Creative Cloud restores the file when it updates.
- Known: Adobe's "too many devices" page still can't draw. Sign out of a device at account.adobe.com instead.
- Photoshop's contextual task bar no longer floats above other apps and takes their clicks (0104).

## 0.5.0 - 2026-10-31

- **Five more apps in the menu and the AdobeWine window:** InDesign, Bridge, Lightroom Classic, Lightroom and Acrobat.
  `adobewine off` closes them too.
- **Acrobat no longer crashes at start** in the setups where it did: two bugs in Wine's signature checking, one a
  race between threads (0103). The background helpers acrotray and AdobeCollabSync stopped aborting too.
- **The Windows side is mapped:** every Windows function imported by 5664 Adobe program files was checked against
  Wine ([docs/DLL-MAP.md](docs/DLL-MAP.md)). Of 107 gaps, 104 are closed (0101, 0102). Most of those report "not
  available here" where Windows without that feature would; they don't add the feature. The other 3 belong to DXVK
  and vkd3d. A function that exists isn't proof it behaves like Windows: that is what the app tests are for.
- Arch: a ready-made package on the release page, installed with `pacman -U`.
- **Now based on Wine 11.20**, with 101 patches. New: patches 0092-0103 (installers, Acrobat, thread start-up).
- Bridge, Lightroom Classic and Lightroom install from Creative Cloud and open (first tests, 2026-10-30).
- Lightroom Classic: 21 everyday functions tested and working, including AI Subject masking. Bridge: 26 tested and working, including Batch Rename, Camera Raw, Image Processor and Output to PDF.
- A failed install no longer breaks the other apps: when Acrobat's installer failed, Wine's rollback deleted the
  Microsoft Visual C++ runtime that every Adobe app needs (patches 0093, 0094).
- **Acrobat Pro installs and works.** Wine can now apply the update patches Acrobat's installer uses (0097, written
  from a behaviour description and checked against Windows: all 3534 of Acrobat's patches come out
  identical), and installs the update's files from the right place (0096, 0098). 22 everyday functions tested and
  working: open and read, comments and highlights, adding text, rotating, form fields, combining, extracting and
  deleting pages, export to Word, Excel, PowerPoint, RTF, text, JPEG and PNG, signing with a digital ID, zoom and
  page layout, and creating a PDF from a JPEG, PNG, BMP, TIFF or GIF (0099: Acrobat converts images in a small
  sandbox and checks who owns its connection to it; Wine now answers as Windows does), printing (through Wine's
  PostScript driver), OCR of a scanned page, and Fill & Sign (text and check marks). Acrobat's Protected Mode is
  switched off (Wine has no sandbox for it).
- Bridge: 26 everyday functions tested and working (browse, previews, ratings, keywords, metadata, collections,
  stacks, batch rename, Camera Raw, Image Processor, the Export panel, contact sheets to PDF, Filter panel, search,
  workspaces).
- Lightroom Classic: 18 everyday functions tested and working (import, ratings, keywords, collections, Develop
  edits and presets, virtual copies, export to JPEG, TIFF, PSD and DNG). Exporting to a folder on a separate
  disk or partition (for example a separate /home) failed with "The file could not be written"; fixed (0095).

## 0.4.1 - 2026-10-25

- New README for people who want to try Linux and keep working with Adobe: install in five steps, what works, what
  to know; the technical parts moved down or into docs/.
- The Flatpak's first start is faster and smaller: from Open to Adobe's installer in about 50 s instead of 90 s,
  and about 210 MB less on disk per user. Setup unpacks the core fonts itself instead of through winetricks
  (2 s instead of 45 s, same files and checksums), hardlinks Windows Installer's copies of Gecko and Mono to the
  downloads instead of storing them twice, and drops the DXVK/vkd3d-proton/nvidia-libs archives once unpacked.
- The first-run window downloads Creative Cloud with curl: Adobe's server ended about half of the previous
  downloads at 1 MB, and three failures in a row stopped the setup with an error.
- Gecko and Mono downloads are checked against their checksums, so a download cut short is fetched again
  instead of kept.

## 0.4.0 - 2026-10-24

- **One file for every distribution: `CCINSTALLER.flatpak`.** Double-click it, click Install in your app store, then
  Open. A small window checks the computer (Vulkan GPU, disk space), sets everything up with a progress bar,
  downloads Adobe's current Creative Cloud installer from adobe.com and starts it, and stops at Adobe's sign-in.
  Afterwards it lists the installed apps with Open buttons, adds them to the app menu, closes them all, and makes
  problem reports (shown in full before anything is sent). After an AdobeWine update it refreshes the setup once.
  The Flatpak carries Wine with all patches, the patched GPU layers, the Windows-side helpers, Selawik as a Segoe UI
  stand-in, winetricks and the rest, on the GNOME runtime from Flathub. Recipe: `packaging/flatpak`, build with
  `packaging/flatpak/make-bundle.sh`; distribution check: `tests/distro/flatpak-check.sh`.
- Setup no longer stops on a brand-new prefix: the InDesign scripting check added for 0088 ended setup when
  InDesign had never been installed (new in 0.3.1), nor where `xrdb` is missing (the desktop's scale
  then cannot be read and 96 DPI is used).
- Setup downloads Gecko and Mono before Wine's first boot and puts them where Wine looks for them, so Wine installs
  and registers them silently instead of asking in a dialog. Adobe's current web installer (5.3.5.13) needs the
  browser engine registered from that first boot; without it the installer window stayed hidden.
- With `ADOBEWINE_LINK_DLLS=1` (set by the Flatpak), setup links Wine's own DLLs into the prefix instead of copying
  them, as Proton does: a new prefix is 773 MB instead of 2.4 GB.
- Shader caches (vkd3d-proton, DXVK) go to `~/.local/share/adobewine/cache/shaders` instead of the folder an app
  was started from.
- `adobewine launchers` writes menu entries that run `ADOBEWINE_EXEC` when it is set (the Flatpak's own command).

- Illustrator: floating panels (Transform, Color, Align...) show again; they were invisible and blocked clicks on
  the part of the canvas they covered (patch 0091).
- InDesign: after double-clicking or dragging over text, Ctrl shortcuts work again (Ctrl+Shift+B typed a "B" over
  the word, Ctrl+A typed "a"). InDesign activates a small invisible window over the selection, and Wine handed it to
  the window manager, which moved the keyboard focus around mid-shortcut (patch 0090).
- After Effects' Render Queue panel works by hand: opening it (Ctrl+Alt+0, or Composition > Add to Render Queue)
  left it blank and stopped After Effects' background work, so scripts timed out. A shape the panel draws failed
  to build in Wine's Direct2D; a group made from it then read freed memory, and the fault left After Effects half
  way through building the panel (patch 0089). Add to Render Queue, Output To and Render now work from the panel.
- InDesign can be scripted from other programs over COM again (VBScript, Python, automation tools): it builds its
  scripting type library with Wine's CreateTypeLib2 and gives hundreds of functions an empty doc string, which made
  Wine's save fail and write nothing, so InDesign answered "unknown name" for DoScript (patch 0088,
  `tests/typelib/emptydoc.c`). Rerun `adobewine setup` after updating: it removes the stale registration, and
  InDesign writes the library on its next start.

## 0.3.1 - 2026-10-23

- Showreel: a short film made entirely in the Adobe apps under AdobeWine, every file created,
  rendered and exported on Linux: https://youtu.be/3Vbzt4cGSQQ. Photoshop painting with pen
  pressure, Illustrator Blob Brush lettering and Pathfinder, an InDesign report (styles, table,
  placed PSD and AI files, PDF export), Audition music (Generate Tones, Studio Reverb, Normalize),
  After Effects 3D titles (Cinema 4D renderer), shape layers, particles and audio spectrum rendered
  with aerender, and the cut, Lumetri grades and transitions in Premiere Pro, exported through
  Media Encoder. The pen strokes come from the simulated tablet (`tools/pen.py`) and most steps were
  scripted.
- `tools/pen.py`: `curve` (a quadratic stroke) and `path` (one stroke through many points, pressure
  swelling from `PEN_LO` to `PEN_HI` and back) for drawing lettering and brush strokes.
- Illustrator's canvas works with mouse and pen while another Adobe app is open: switching apps left the
  other app's window on top in Wine's own window order, so Illustrator ignored every click and drag on
  the canvas (patch 0087, `tests/zorder/zorder.c`).
- Scripting an Adobe app over COM (as automation tools and other apps do) works again after the
  app was killed or crashed and restarted; Wine's rpcss kept the dead instance's registration
  (patch 0086).

## 0.3.0 - 2026-10-21

- Packages: the AUR packages build the patched vkd3d-proton and CUDA bridge the After Effects viewers
  need (`scripts/build-gpu-deps.sh`) and `adobewine setup` installs them; rerun `adobewine setup`
  after updating.
- Premiere Pro on AMD GPUs with Mesa's OpenCL (rusticl): it quit right after the splash
  because Wine's OpenCL lacked `clCreateCommandQueueWithProperties`, which Premiere's OpenVINO GPU
  plugin imports (patch 0085, `tests/opencl/cqprops.c`; confirmation on AMD pending). Found with
  the logs in #15; on older releases, `OCL_ICD_VENDORS=/nonexistent adobewine premiere`
  works around it.
- Premiere Pro no longer freezes for good while dragging clips in the timeline (a lock-order
  deadlock in the offscreen-surface re-copy, patch 0083), and its UI no longer spends most of its
  time recompiling Direct2D shaders for every render target (patch 0084, render targets ~25x faster
  to create). Both by @Cikappa2904 (#14), with `tests/layered/flushrace.c` and `tests/d2d/rtcreate.c`.
- Real production job as an end-to-end test: a 320-layer After Effects comp with animated captions
  renders like on Windows, and its Premiere cut, with the comp through Dynamic Link (a headless After
  Effects renders it), exports 10 s in 14.5-20 s (Windows 19.6 s); the output matches Windows' export of the same cut
  (SSIM 0.993, PSNR 49 dB, audio identical).
- Premiere Pro: the Import and Export modes draw; they stayed black. The main window has its own
  always-black Direct3D swapchain that was copied over the modes' child windows (patch 0082).
- After Effects: the Composition and Layer viewers show the composition again with GPU (CUDA) rendering on
  NVIDIA; they stayed black. AE passes CUDA frames to its Direct3D 12 viewer through CUDA interop: patches
  0079-0081, a vkd3d-proton patch (shared buffers exportable) and a CUDA bridge patch (D3D11 interop,
  D3D handles through Wine's D3DKMT), built by `scripts/build-gpu-deps.sh` and installed by setup.
- Pen tablets work under XWayland without extra software (patch 0075): Photoshop (set
  `UseSystemStylus 0` in `PSUserConfig.txt`), Illustrator and After Effects follow pen pressure, and
  InDesign and Premiere get the pen as a pen. Wine now reads the tablet through XInput2 and also
  delivers it as Windows Ink pen input. `tools/pen.py` simulates a pen for testing; `tests/pen` has
  the test scripts and a probe (#13).
- After Effects: no more "Direct2D Drawbot error" on every redraw; its panels draw again (patch 0076).
- Creative Cloud's self-update to 6.11 no longer takes the whole desktop session down: a helper
  started without a desktop made Wine start explorer after explorer (250 in a second) until X ran
  out of clients and memory and swap filled (patch 0072). New `tools/sandbox.sh` runs a command
  in a memory-capped systemd scope and kills it if it runs away, or when X connections near
  XWayland's limit.
- Creative Cloud's update helpers get a desktop (patch 0073) and, running with a restricted token,
  can read the display configuration again (patch 0074; before, they saw a 1024x768 screen).
  Helpers that reach Wine's window code before user32 sets it up no longer hang on their first
  window or lose the display configuration (patch 0077); the step that swaps the updated files in
  now finishes, and the 6.11 self-update completes on its own, including the Visual C++ runtime
  it installs (patch 0078).
- Creative Cloud's Adobe Fonts sync no longer makes every program started afterwards crash (patch
  0078): a font it added and removed again that has the same name as one of your system fonts (Open
  Sans) corrupted Wine's font list in each new process. This was behind the VC++ installer failing
  during the update and the storms of crashing console windows.
- Photoshop rendering and speed on Wayland/NVIDIA, by nvb-uy (#12): text without FreeType
  auto-hinting and with quarter-pixel glyph positions like on Windows, no colour fringes next to
  Direct2D text (`config/fonts.conf`), multisampled and analytic antialiasing in Direct2D,
  antialiased GDI+ paths and lines (Wine MR 12221 by Thomas Ritter), offscreen swapchains paced
  to the display refresh rate, and AdobeNotificationHelper no longer aborts (patches 0063-0071).
- Heap patch 0027 revised: emptied heap segments are still kept mapped for apps that touch freed
  memory, but are no longer reused, so allocations are placed as in stock Wine (Wine's kernel32 heap
  test had 4 failures on 32-bit). New test tests/heap/keep.c.
- After Effects loads the Mocha AE plug-in (patch 0054, private assemblies through a `.config`
  file's privatePath). It was written right after 0.1.0 but had been left out of the public
  patch set by mistake.

## 0.2.2 - 2026-10-11

- After Effects renders: adding a comp to the Render Queue no longer kills its main thread (stack
  overflow in Wine's Direct2D triangulation, patch 0061). Tested with a real 300-layer comp.
- winedbg can attach to processes whose main thread has exited (patch 0062).
- Desktop file picker (experimental, `WINE_FORCE_PORTAL=1`): After Effects' "Format:" list shows its real
  label instead of "Option 1" (patch 0060b). Portal tests added in tests/portal.
- HiDPI: `adobewine setup` sets Wine's DPI from your desktop's scale (Xft.dpi), so the Adobe apps are
  no longer tiny on 1.5x/2x screens; `--dpi N` chooses another value.
- Illustrator's PSD and SVG exports use Myriad Pro like on Windows (they fell back to Times New
  Roman): the launcher puts Adobe's core fonts (Myriad Pro, Minion Pro) from an installed app into
  Common Files\\Adobe\\Fonts, the shared folder Adobe's installers create on Windows.

## 0.2.1 - 2026-10-10

- `adobewine aftereffects` starts After Effects (newest installed release).
- The launcher notices an app that closed but did not exit (no window, process still there) and
  ends only that app, instead of handing the new launch to it so that nothing opens.
- `bin/env.sh` works when sourced from zsh.
- Patch 0039 revised: chunked keep-alive replies no longer drop their connection (Wine's
  winhttp:notification tests pass again), and WinHttpReadData no longer waits to fill the
  buffer when some data is already there. New test: tests/winhttp/readavail.c.
- Patch 0035 revised: local scripts' load event fires after their 'complete' state change, as in
  IE, so Wine's mshtml script tests no longer hang. New test page: tests/mshtml/loadevents.html.

## 0.2.0 - 2026-10-10

- Wine 11.18 with 59 patches.
- Patch 0058: `DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL`, which Photoshop's GPU check asks for
  (switch87, #6).
- Setup makes Segoe UI from Selawik when no Windows fonts are given, so Photoshop's menu bar
  no longer hangs without them (switch87, #3).
- Setup reports Direct3D 12 feature level 12_0/12_1 on GPUs whose Vulkan driver offers only 11_x
  (e.g. Mesa on Gen9 Intel), so Photoshop finds the GPU and Camera Raw can edit (switch87, #4).
- `adobewine <app>` and the menu entries start the newest installed release (e.g. Photoshop
  2025), and menu entries get the app icons again (switch87, #5).
- Gentoo install guide for the `::snakebyte` overlay (switch87, #7).
- Patch 0043 fixed: a program that added a font itself and then listed fonts could lose a font
  family or hang (found by Wine's own gdi32 tests).
- Patch 0046 narrowed: Wine's winhttp notification tests pass again; Photoshop still closes
  cleanly.
- Creative Cloud web installer 2.14.0.82 no longer shows a blank white window: patches 0055-0057
  (mshtml ChildNode methods and `indeterminate`, jscript `Object.entries/values/assign`). Cause
  found by NickPittas (#2). The temporary launcher workaround for 0.1.0 runtimes is gone again,
  as the runtime now has the fix.
- Experimental, off by default: Windows file dialogs can use your desktop's own file picker
  (XDG portal) with `WINE_FORCE_PORTAL=1`; After Effects' import options show in it. Patches
  0060a/0060b, ported from NickPittas' AE4Linux (LGPL-2.1+) and Wine merge request 10060 by
  Alexander Wilms.

## 0.1.0 - first public testing release

- Wine 11.18 with 53 patches (3 from PhialsBasement's Adobe installer work, 50 new).
- Tested on CachyOS with an NVIDIA RTX 4070 Laptop GPU: Creative Cloud desktop 6.10,
  Photoshop 27.10, Illustrator 30.8, Premiere Pro 26.5, Audition 26.5 and Media Encoder 26.5
  (see docs/STATUS.md).
- `adobewine` command: setup, app launching with Linux file paths, clean shutdown,
  sign-in fix, desktop menu entries, opt-in scrubbed crash reports.
- AUR packages `adobewine` (build) and `adobewine-bin` (prebuilt).
