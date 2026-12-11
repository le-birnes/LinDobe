# After Effects and AI assistants (MCP)

LinDobe can connect After Effects to an AI assistant that speaks the Model Context Protocol (MCP), such as Claude
Code, Claude Desktop or Cursor. The assistant can then look at your project and work in it: create comps and layers,
set keyframes and expressions, add effects and presets, drive animation from audio or data, render frames to check
its own work, and render with aerender.

LinDobe does not write these tools itself. It runs two community projects, unchanged, as one server:

- [kumoproductions/mcp-aftereffects](https://github.com/kumoproductions/mcp-aftereffects) (MIT, kumo.productions):
  the `ae_*` tools. Over 500 operations (`ae_catalog` lists them, `ae_do` runs them), each call one undo step,
  frame renders, project export and import as JSON.
- [a-y-ibrahim/after-effects-mcp](https://github.com/a-y-ibrahim/after-effects-mcp) (MIT, based on the original
  work by Dakkshin): effects and presets, audio-driven and data-driven animation, markers, text and templates,
  contact sheets, reference matching, render queue and aerender.

Where both offer the same thing, only one tool is shown (set `LINDOBE_AE_MCP_ALL=1` to see all). Thanks to both
authors: if a tool misbehaves in a way that is not about Linux, their projects are the place to report it.

## Setup

The Flatpak includes everything this needs. With the Arch package or the tarball, install Node 18 or newer and npm
(`sudo pacman -S nodejs npm git` on Arch; without git, setup downloads the same versions with curl). After Effects
must be installed and started once with LinDobe. Close After Effects, then:

```sh
lindobe mcp aftereffects setup
```

(Flatpak: `flatpak run --command=lindobe io.github.le_birnes.LinDobe mcp aftereffects setup`.)

This downloads both projects at tested versions into `~/.local/share/lindobe/ae-mcp`, builds them (npm install
scripts off) and adds LinDobe's agent to After Effects' startup scripts in your prefix. It turns on After Effects'
"Allow Scripts to Write Files and Access Network" preference, which the agent needs. At the end it prints how to add
the server to your assistant, for example:

```sh
claude mcp add after-effects -- lindobe mcp aftereffects serve
# Flatpak:
claude mcp add after-effects -- flatpak run --command=lindobe io.github.le_birnes.LinDobe mcp aftereffects serve
```

Start After Effects with LinDobe as usual. The agent starts with it; no panel has to be opened.

- `lindobe mcp aftereffects status` checks the connection (also available to the assistant as `lindobe_ae_status`).
- `lindobe mcp aftereffects setup` again updates; `lindobe mcp aftereffects uninstall` removes the agent and the
  downloaded projects.

In the Flatpak, the assistant's server runs in a sandbox of its own and sends aerender and After Effects' scripting
calls through LinDobe to the sandbox that already runs Wine, as `lindobe run` does. aerender's progress then shows up
when it finishes rather than while it runs.

## How it works

Both projects talk to After Effects through files: a request is written to a folder, a script inside After Effects
picks it up, runs it and writes the answer next to it. On Linux, LinDobe puts these folders inside the Wine prefix
so both sides see the same files, and installs one startup script (the "agent") that serves both projects. For
a-y-ibrahim's project, which normally needs its panel open, the agent runs the same code without the panel.

Paths are translated both ways: you and the assistant use Linux paths (`/home/you/footage/clip.mov`), After Effects
gets the Windows path Wine shows it (`Z:\home\you\footage\clip.mov`), and paths After Effects reports come back as
Linux paths. aerender runs through LinDobe's Wine; the agent does not load inside aerender.

## Safety

The tools can create, change and delete things in the open project (each call can be undone with one Edit > Undo).
For a look-only session set `AE_MCP_READONLY=1` in the server's environment. Running free-form ExtendScript
(`eval.run`) is off unless `AE_MCP_ENABLE_EVAL=1` is set. Anything that can write to the request folders inside
your prefix can run scripts in After Effects; the folders are private to your user.

## Known limits

- An uncaught script syntax error makes After Effects show a modal "Unable to execute script" alert that blocks the
  next commands until it is closed. This is After Effects' own behaviour, the same on Windows.
- a-y-ibrahim's `animate-to-audio` writes one number per keyframe: it can drive Opacity or a slider, not Scale or
  Position.
- In the Flatpak, After Effects reaches only your home folder, `/media`, `/mnt` and `/run/media`. A save or render to
  a path elsewhere (say `/opt/...`) is reported as done, but nothing is written.
- aerender uses After Effects' default output module, so the file type can differ from the extension asked for
  (H.264 gives `.mp4`).
