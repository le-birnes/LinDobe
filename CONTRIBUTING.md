# Contributing to LinDobe

Thank you for helping. Day to day, LinDobe is tested on one laptop with NVIDIA and Intel graphics. Every
report from other hardware is valuable, good or bad, and AMD is what we need most
([#224](../../issues/224)).

## Testing and reporting

- **Works for you?** Open a [compatibility report](../../issues/new?template=compatibility.yml)
  with your distribution, GPU and what you tried. "Photoshop 2027 works on Fedora 44 with
  an RX 7800 XT" is a useful report.
- **Something broke?** Run `lindobe report`. It asks what you were doing (for example
  "opened a 200 MB .ai file, the system froze"), collects the details with personal data
  removed (see [docs/REPORTING.md](docs/REPORTING.md)), or open a
  [bug report](../../issues/new?template=bug.yml).
- **Questions, ideas, other Adobe apps**: [Discussions](../../discussions).

Please do not post Adobe installers, Adobe binaries, licence files, access tokens or
anything copied from your Adobe account.

## Patches

1. Find the difference: run the failing scenario with Wine debug channels
   (`WINEDEBUG=+err,+seh,+loaddll` plus the relevant module, e.g. `+d2d`, `+winhttp`).
2. Write a small Windows test program for it (see `tests/`, built with
   `x86_64-w64-mingw32-gcc`). If you have Windows, run it there too: the Windows result is
   the reference.
3. Fix Wine so it gives the Windows result, without breaking Wine's own conformance tests
   for that module (`make -C <build>/dlls/<module>/tests test` when practical).
4. Add the patch as `patches/NNNN-module-short-description.patch` (`git diff` against Wine
   11.20 with all earlier patches applied), the test under `tests/`, and a line in
   `docs/PATCHES.md`.
5. Open a pull request saying what Adobe workflow it fixes and how you checked it.

`scripts/build-wine.sh` rebuilds from a clean tree with all patches. CI checks that
every patch still applies to Wine 11.20.

## AI tools

You can use them here: LinDobe itself is built with a lot of help from Claude, an AI coding assistant. Say so in the
pull request, and only send what you have tried in the real app and can explain.

## Wine itself

Many of these patches are general Wine fixes. WineHQ doesn't accept AI-written code, though, and most of ours is
written with AI help, so please don't submit these patches there. What does help every Wine user is a fix that you
wrote yourself: send that to [WineHQ](https://gitlab.winehq.org/wine/wine) and tell us. Once it's in Wine, we can
drop our own patch.

## Ground rules

- No licence circumvention, cracks, or anything that weakens Adobe's sign-in. LinDobe
  must stay usable only with a legitimate subscription.
- Be kind; see [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).
- By contributing you agree your contribution is licensed under LGPL-2.1-or-later.
- Everybody gets credit. Your name goes into the commit, the change log and [CREDITS.md](CREDITS.md), also when your code
  came in an issue and not as a pull request. A check stops a change that forgets it (`scripts/check-credits.py`). If you
  would rather not be named, tell us.
