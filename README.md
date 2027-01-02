# LinDobe

**An Adobe adapter for Wine on Linux: run Photoshop, Illustrator, Premiere Pro, Lightroom, Acrobat and more.**

LinDobe was called AdobeWine until November 2026. The project was renamed to avoid using a trademarked name. It's an independent project, not made by or affiliated with Adobe.
Since version 0.7 the command, the packages and the Flatpak have the new name, too. If you still use an older version, [this is what changes](docs/INSTALL.md#coming-from-lindobe-06-or-earlier).

Hi, and welcome! Thanks for stopping by.

LinDobe is for people who would like to try Linux but need Adobe's apps for their work. You install it, sign
in with your own Adobe account, and use the apps as usual, with your graphics card doing the heavy lifting.

It's made for people who just want to enjoy their software: one package to install, no Wine knowledge needed.
AI was used as a tool to build it, and we say so plainly: see [Why this exists](#why-this-exists).

**See it in action:** [a short showreel (1:24)](https://youtu.be/3Vbzt4cGSQQ), made entirely in these apps on
Linux, from the painting to the final export.

> **Still early (0.9.6).** LinDobe is built and tested day to day on one Arch-based laptop (CachyOS, NVIDIA RTX
> 4070). The installer also runs on Fedora, Ubuntu, Debian, Linux Mint, openSUSE and others, but those have had less
> real-world use. If you try it, please tell us how it went, good or bad: it really helps.

## Install it (about 2 minutes, plus Adobe's download)

You need: a Linux computer with a graphics card from the last few years, about 25 GB of free space, and an Adobe
Creative Cloud subscription.

1. **Download** `CCINSTALLER.flatpak` from the [releases page](../../releases) (the newest is at the top).
2. **Double-click** the file. Your app store opens (GNOME Software, KDE Discover or Mint's Software Manager).
   Click **Install**.
3. **Open LinDobe** from your app menu. It checks your computer, sets everything up, downloads Creative Cloud
   from Adobe and starts it. This takes about a minute.
4. **Sign in** with your Adobe account in the window that appears.
5. **Install your apps** (Photoshop, Premiere Pro…) from Creative Cloud, as you would on Windows or a Mac.
   They show up in the LinDobe window and in your app menu.

**Nothing happens when you double-click?** Your system doesn't have Flatpak yet (Ubuntu and Debian don't by
default). Open a terminal, type this once, then try again:

```sh
sudo apt install flatpak gnome-software-plugin-flatpak
```

**Something not working?** Click **Report a problem** in the LinDobe window. It shows you the report before
anything is sent, and without a GitHub account you can copy it into a comment. More help:
[docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md).

## What works

**Short version: almost everything we've tried.** Every app below installs, opens, saves and exports. We check
functions one by one against the same thing done on Windows, and of the roughly 900 menu items, effects and export
presets checked so far, about ten behave differently. Most functions haven't been checked yet, and that doesn't mean
they're broken: it means nobody has tried them under LinDobe and told us. If something fails for you, it's probably
new to us, so please [tell us](../../issues/new?template=compatibility.yml).

"Well tested" means we use the app for real work and its main tasks have been checked against Windows. "Less tested"
means it works in our tests, but we've used it less, so expect more rough edges.

| App | Versions tested | State |
|---|---|---|
| Creative Cloud | current desktop app | Well tested: sign in, install, update and open apps, fonts, files |
| Photoshop | 2026, 2027 | Well tested: editing, layers, type, filters, Remove Background, Generative Fill, export. All 75 filters and adjustments checked give the same result as on Windows |
| Illustrator | 2026, 2027 | Well tested: shapes, pen, type, effects, Pathfinder, Image Trace, save and export |
| Premiere Pro | 2026, 2027 | Well tested: import, editing, color (Lumetri), titles, playback, fast NVIDIA export |
| Media Encoder | 2025, 2027 | Well tested: export queue, presets, GPU-accelerated encoding |
| Audition | 2026, 2027 | Well tested: recording, multitrack, effects, noise reduction, mixdown |
| After Effects | 2026, 2027 | Less tested: opens and renders real projects, 3D text, effects |
| InDesign | 2026, 2027 | Less tested: layout, styles, tables, placed images, PDF export |
| Lightroom Classic | 16 | Well tested: import, ratings, keywords, collections, Develop, AI masking, export to JPEG, TIFF, PSD and DNG |
| Lightroom (the cloud one) | 10 | Less tested: opens, edits and exports |
| Bridge | 2026, 2027 | Well tested: browsing, previews, metadata, batch rename, Camera Raw, Image Processor, contact sheets |
| Animate | 2024, 2027 | Less tested: drawing, shape tweens, video export through Media Encoder, SWF and HTML5 Canvas publishing |
| Acrobat Pro | 2026 (26.003) | Well tested: read, comment, edit, combine, export to Word, Excel and PowerPoint, sign, OCR, print. Protected Mode is off |

LinDobe follows Adobe's current releases, so the newest version is the one to use. Older versions aren't checked.

Details for each app, and the known problems: [docs/STATUS.md](docs/STATUS.md).

## Good to know

- **You need your own Adobe subscription.** LinDobe contains no Adobe software and doesn't crack or bypass
  anything: you download Creative Cloud from Adobe and sign in normally.
- **NVIDIA is the best-tested graphics card.** On Intel Iris Xe, Photoshop and Premiere pass our main tests. AMD has one
  tester so far: Photoshop and Premiere work on an RX 7900 XTX. If you have a Radeon,
  [we'd love your help](https://github.com/le-birnes/LinDobe/issues/224). On AMD and Intel, Premiere and Media Encoder need
  the OpenCL driver of the card's maker: the Flatpak has both inside, and otherwise LinDobe tells you which package is
  missing. NVIDIA-only features (CUDA, NVENC) aren't available on AMD or Intel, just like on Windows.
- **After Effects can use a lot of memory** while previewing Cinema 4D scenes. Turning off *Cache Frames When
  Idle* and *Multi-Frame Rendering* keeps it in check.
- **AI assistants can work in the Adobe apps.** `lindobe mcp setup` connects Claude, Cursor and other MCP clients to
  Photoshop, Illustrator, InDesign, Premiere, After Effects, Audition, Animate, Media Encoder, Bridge, Acrobat,
  Lightroom and Lightroom Classic, mostly through community projects; see [AI assistants](docs/MCP.md).
- **Your own programs can control the apps, too,** from outside: C++, VBScript, Visual Basic 6 or .NET.
  [What they need](docs/OWN-TOOLS.md).
- **Plug-in packages (`.ccx`, `.zxp`) and Photoshop's brushes, actions and patterns open with a double-click,** as on
  Windows: [Plug-ins and presets](docs/PLUGINS.md).
- **Not affiliated with Adobe.** "Adobe", "Photoshop", "Illustrator", "Premiere Pro", "Audition" and "Creative
  Cloud" are trademarks of Adobe Inc., used here only to say which programs LinDobe runs.

## Other ways to install

- **Arch Linux, CachyOS, EndeavourOS, Manjaro, Garuda:** download the package and install it, on the platform LinDobe is developed on:

  ```sh
  curl -LO https://github.com/le-birnes/LinDobe/releases/download/v0.9.6/lindobe-0.9.6-1-x86_64.pkg.tar.zst
  sudo pacman -U lindobe-0.9.6-1-x86_64.pkg.tar.zst
  lindobe setup
  ```

  Then see [docs/INSTALL-ARCH.md](docs/INSTALL-ARCH.md). LinDobe isn't on the AUR yet.
- **Gentoo:** the `::snakebyte` overlay, maintained outside this project. See
  [docs/INSTALL-GENTOO.md](docs/INSTALL-GENTOO.md).
- **Build it yourself, any distribution:** [docs/INSTALL.md](docs/INSTALL.md).
- **The code without GitHub:** a mirror on our own site, kept in step with GitHub:
  `git clone https://ferrarivoz.com/git/AdobeWine.git`

Which distributions, graphics cards and desktops should work: [docs/COMPATIBILITY.md](docs/COMPATIBILITY.md).

## Why this exists

I'm not a Wine developer. I needed Adobe's apps for my work and didn't want to keep Windows just for them, so I
built this for my own laptop, with a lot of help from Claude, an AI coding assistant. I'm sharing it because many
people want to leave Windows or macOS but keep working with Adobe. Your reports, fixes and criticism are what will
make it work for everyone else.

If you like this project and are feeling generous, help me buy some
[treats for my dogs](https://ferrarivoz.com/treat/) (and some tokens!).

## Help and feedback

- **Tried it?** Tell us your distribution, graphics card and what happened in a
  [compatibility report](../../issues/new?template=compatibility.yml), or use the Report a problem button.
- **Questions and ideas:** [Discussions](../../discussions). Where this is going: [docs/ROADMAP.md](docs/ROADMAP.md).
- **Want to help build it?** See [CONTRIBUTING.md](CONTRIBUTING.md). Patches are especially welcome for AMD and
  Intel graphics.

## How it works (for the curious)

LinDobe is [Wine](https://www.winehq.org) 11.20, the compatibility layer that also runs Windows games on Steam,
plus more than 300 patches for what Adobe's apps need. Most come from comparing the same task on Windows and under Wine,
with a small test program that shows the difference. Every fix is listed in [docs/PATCHES.md](docs/PATCHES.md), the
method is in [docs/HOW-IT-WORKS.md](docs/HOW-IT-WORKS.md), and the code is public under Wine's own license. WineHQ doesn't accept AI-written code, so these fixes aren't
submitted there. Which Windows functions Adobe's apps call, and what happens with each one, is
mapped in [docs/DLL-MAP.md](docs/DLL-MAP.md). What changed in each version: [CHANGELOG.md](CHANGELOG.md).

Thanks to [PhialsBasement](https://github.com/PhialsBasement), whose Adobe installer work for Wine started the
first patches, and to everyone who has sent fixes, tests and reports. They are all named in [CREDITS.md](CREDITS.md).

## License

The patches and scripts are licensed under the GNU LGPL 2.1 or later, the same as Wine (see [LICENSE](LICENSE)).
DXVK, vkd3d-proton, nvidia-libs, Intel's OpenCL driver, wine-gecko and wine-mono come from their own projects and keep their own licenses.
The included Selawik font is Microsoft's, under the SIL Open Font License ([fonts/](fonts/README.md)).
