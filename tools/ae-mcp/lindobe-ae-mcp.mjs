#!/usr/bin/env node
// lindobe-ae-mcp: one MCP server for Adobe After Effects running under LinDobe (Wine).
// It runs two community servers unchanged and offers their tools as one set:
//   kumoproductions/mcp-aftereffects (MIT, kumo.productions): ae_* tools, undo-grouped operations, render frames;
//   a-y-ibrahim/after-effects-mcp (MIT, original work by Dakkshin): effects, presets, audio, data, aerender, ...
// Both reach After Effects through LinDobe's resident agent (installed by `lindobe-ae-mcp setup`), so no panel
// has to be open. Linux paths in arguments are given to After Effects as Z: paths; Windows paths in results are
// shown as Linux paths. Where both offer the same thing, kumoproductions' tool is kept (LINDOBE_AE_MCP_ALL=1 keeps all).
// Protocol: MCP over stdio (newline-delimited JSON-RPC). No dependencies beyond Node 18+.
import { spawn } from "node:child_process";
import fs from "node:fs";
import net from "node:net";
import path from "node:path";
import readline from "node:readline";
import { fileURLToPath } from "node:url";

const HERE = path.dirname(fileURLToPath(import.meta.url));
const VERSION = "0.1.0";
const cfgFile = process.env.LINDOBE_AE_MCP_CONFIG || path.join(HERE, "config.json");
const cfg = JSON.parse(fs.readFileSync(cfgFile, "utf8"));
const log = (...a) => process.stderr.write("[lindobe-ae-mcp] " + a.join(" ") + "\n");

// a-y-ibrahim tools that kumoproductions covers at least as well (its operation in parentheses)
const DUPLICATES = {
  "run-script": "ae_do eval.run", "execute-script": "ae_do eval.run", "get-results": "results come back directly",
  "check-bridge": "lindobe_ae_status", "create-composition": "comp.create", "list-project-items": "ae_project_info",
  "inspect-comp": "ae_comp_info", "inspect-layer": "ae_layer_info", "delete-layer": "layer.delete",
  "duplicate-layer": "layer.duplicate", "set-layer-parent": "layer.set_parent", "reorder-layer": "layer.move",
  "setLayerKeyframe": "keyframe.add", "setLayerExpression": "expression.set", "remove-effect": "effect.remove",
  "list-layer-effects": "effect.list_on_layer",
};
const KEEP_ALL = process.env.LINDOBE_AE_MCP_ALL === "1";

// ---------- paths between Linux and Wine
const rootEntries = new Set(fs.readdirSync("/"));
const prefixC = path.join(cfg.prefix, "drive_c");
function linuxToWin(s) {
  if (typeof s !== "string" || !s.startsWith("/") || s.includes("\n") || s.length > 4096) return s;
  const first = s.split("/")[1];
  if (!first || !rootEntries.has(first)) return s;           // "/hello" in a text layer stays text
  if (s === prefixC || s.startsWith(prefixC + "/")) return "C:" + s.slice(prefixC.length).replace(/\//g, "\\");
  return "Z:" + s.replace(/\//g, "\\");
}
const drives = {};
for (const d of fs.readdirSync(path.join(cfg.prefix, "dosdevices"))) {
  if (/^[a-z]:$/i.test(d)) try { drives[d[0].toLowerCase()] = fs.realpathSync(path.join(cfg.prefix, "dosdevices", d)); } catch {}
}
function winToLinux(s) {
  if (typeof s !== "string") return s;
  return s.replace(/\b([A-Za-z]):[\\/]((?:[^\\/:*?"<>|\r\n]+[\\/]?)*)/g, (m, letter, rest) => {
    const root = drives[letter.toLowerCase()];
    return root ? path.posix.join(root, rest.replace(/\\/g, "/")) : m;
  });
}
const walk = (v, f) => Array.isArray(v) ? v.map((x) => walk(x, f))
  : v && typeof v === "object" ? Object.fromEntries(Object.entries(v).map(([k, x]) => [k, walk(x, f)]))
  : f(v);
function fixResultText(text) {
  try { return JSON.stringify(walk(JSON.parse(text), winToLinux), null, 2); } catch { return winToLinux(text); }
}

// ---------- the two upstream servers
class Child {
  constructor(name, script, env) {
    this.name = name; this.script = script; this.env = env; this.pending = new Map(); this.n = 0;
    this.tools = []; this.ready = null; this.error = null;
  }
  start() {
    if (this.ready) return this.ready;
    this.ready = (async () => {
      if (!fs.existsSync(this.script)) throw new Error(this.name + ": not built (" + this.script + "); run setup");
      this.proc = spawn(process.execPath, ["--import", path.join(HERE, "wine-paths.mjs"), this.script],
        { env: { ...process.env, ...this.env, WINEPREFIX: cfg.prefix }, stdio: ["pipe", "pipe", "pipe"] });
      this.proc.on("exit", (code) => {
        this.error = this.name + " exited (" + code + ")"; this.ready = null;
        for (const [, p] of this.pending) p.reject(new Error(this.error));
        this.pending.clear();
      });
      readline.createInterface({ input: this.proc.stdout }).on("line", (line) => {
        let msg; try { msg = JSON.parse(line); } catch { return; }
        if (msg.id !== undefined && this.pending.has(msg.id)) {
          const p = this.pending.get(msg.id); this.pending.delete(msg.id);
          msg.error ? p.reject(Object.assign(new Error(msg.error.message), { rpc: msg.error })) : p.resolve(msg.result);
        }
      });
      readline.createInterface({ input: this.proc.stderr }).on("line", (l) => log(this.name + ": " + l));
      await this.request("initialize", { protocolVersion: "2025-06-18", capabilities: {}, clientInfo: { name: "lindobe-ae-mcp", version: VERSION } });
      this.notify("notifications/initialized");
      this.tools = (await this.request("tools/list", {})).tools || [];
      this.error = null;
    })().catch((e) => { this.error = e.message; this.ready = null; throw e; });
    return this.ready;
  }
  request(method, params) {
    const id = ++this.n;
    return new Promise((resolve, reject) => {
      this.pending.set(id, { resolve, reject });
      this.proc.stdin.write(JSON.stringify({ jsonrpc: "2.0", id, method, params }) + "\n");
    });
  }
  notify(method, params) { this.proc.stdin.write(JSON.stringify({ jsonrpc: "2.0", method, params }) + "\n"); }
}
const kumo = new Child("kumoproductions", cfg.kumo.script, { TMPDIR: cfg.kumo.tmpdir, AE_MCP_EXE: cfg.kumo.afterfx });
const ayi = new Child("a-y-ibrahim", cfg.ayi.script, { AE_MCP_BRIDGE_DIR: cfg.ayi.bridgeDir, AE_AERENDER_PATH: cfg.ayi.aerender });
const children = [kumo, ayi];

// ---------- the merged tool list
const route = new Map();
const STATUS_TOOL = {
  name: "lindobe_ae_status",
  title: "After Effects connection (LinDobe)",
  description: "Check the connection to After Effects under LinDobe: whether After Effects runs, whether LinDobe's agent " +
    "answers for both tool sets, the Wine prefix and the folders used. Call this first when tools time out.",
  inputSchema: { type: "object", properties: {}, additionalProperties: false },
};
async function listTools() {
  await Promise.allSettled(children.map((c) => c.start()));
  route.clear();
  const tools = [STATUS_TOOL];
  for (const c of children) for (const t of c.tools) {
    if (c === ayi && !KEEP_ALL && DUPLICATES[t.name]) continue;
    if (route.has(t.name)) continue;
    route.set(t.name, c);
    tools.push(c === ayi ? { ...t, description: (t.description || "") + " [a-y-ibrahim tool set]" } : t);
  }
  return tools;
}

function heartbeats() {
  const dir = path.join(cfg.kumo.tmpdir, "mcp-aftereffects", "runtime", "instances");
  const out = [];
  try {
    for (const id of fs.readdirSync(dir)) {
      try {
        const hb = JSON.parse(fs.readFileSync(path.join(dir, id, "heartbeat.json"), "utf8"));
        out.push({ id, ageSeconds: Math.round((Date.now() - hb.ts) / 100) / 10, busy: hb.busy, project: hb.projectName, served: hb.served });
      } catch {}
    }
  } catch {}
  return out.filter((h) => h.ageSeconds < 60);
}
function wineServerUp() {  // the prefix's Wine server accepts connections (works from any Flatpak sandbox of the app)
  let sock;
  try {
    const st = fs.statSync(cfg.prefix);
    sock = `/tmp/.wine-${process.getuid()}/server-${st.dev.toString(16)}-${st.ino.toString(16)}/socket`;
  } catch { return Promise.resolve(false); }
  return new Promise((resolve) => {
    const c = net.connect(sock, () => { c.destroy(); resolve(true); });
    c.on("error", () => resolve(false));
    c.setTimeout(1000, () => { c.destroy(); resolve(false); });
  });
}
async function aeRunning() {
  // The agent's heartbeat: written every second, but not while After Effects is busy with a long command
  const hb = heartbeats();
  if (hb.some((h) => h.ageSeconds < 10)) return true;
  if (procHasAe()) return true;                   // outside the Flatpak: the process itself
  return hb.length > 0 && await wineServerUp();   // a busy agent, while Wine still runs for this prefix
}
function procHasAe() {
  try {
    for (const pid of fs.readdirSync("/proc")) {
      if (!/^\d+$/.test(pid)) continue;
      let cmd; try { cmd = fs.readFileSync("/proc/" + pid + "/cmdline", "utf8"); } catch { continue; }
      if (/Support Files.AfterFX\.exe/i.test(cmd) && !/IPCBroker/i.test(cmd)) return true;
    }
  } catch {}
  return false;
}
async function status() {
  await Promise.allSettled(children.map((c) => c.start()));
  const s = {
    lindobeAeMcp: VERSION, prefix: cfg.prefix, afterEffects: cfg.aeDir, afterEffectsRunning: await aeRunning(),
    kumoproductions: { server: kumo.error || (kumo.tools.length ? "up, " + kumo.tools.length + " tools" : "not started"),
                       liveAgents: heartbeats() },
    "a-y-ibrahim": { server: ayi.error || (ayi.tools.length ? "up, " + ayi.tools.length + " tools" : "not started"),
                     bridgeFolder: cfg.ayi.bridgeDir },
  };
  if (ayi.tools.length) {
    try {
      const r = await ayi.request("tools/call", { name: "check-bridge", arguments: {} });
      s["a-y-ibrahim"].bridge = JSON.parse(r.content[0].text);
    } catch (e) { s["a-y-ibrahim"].bridge = { ok: false, error: e.message }; }
  }
  const hints = [];
  if (!s.afterEffectsRunning) hints.push("Start After Effects with LinDobe; the agent starts with it.");
  else if (!s.kumoproductions.liveAgents.length) hints.push("After Effects runs but LinDobe's agent does not answer: was it started before `lindobe-ae-mcp setup`? Restart After Effects. Is a dialog open in After Effects?");
  s.hints = hints;
  return s;
}

async function callTool(name, args) {
  if (name === STATUS_TOOL.name) return { content: [{ type: "text", text: JSON.stringify(walk(await status(), winToLinux), null, 2) }] };
  if (!(await aeRunning())) return { content: [{ type: "text", text: "After Effects is not running under LinDobe, or its agent does not answer. Start it " +
    "(the agent starts with it; close any open dialog in it), then try again. lindobe_ae_status shows the connection." }], isError: true };
  if (!route.size) await listTools();
  const c = route.get(name);
  if (!c) return { content: [{ type: "text", text: "Unknown tool: " + name }], isError: true };
  await c.start();
  const r = await c.request("tools/call", { name, arguments: walk(args || {}, linuxToWin) });
  for (const item of r.content || []) if (item.type === "text") item.text = fixResultText(item.text);
  return r;
}

// ---------- `node lindobe-ae-mcp.mjs --status`: the status report in a terminal
if (process.argv.includes("--status")) {
  const s = walk(await status(), winToLinux);
  console.log(JSON.stringify(s, null, 2));
  for (const c of children) c.proc?.kill();
  process.exit(s.afterEffectsRunning && s.kumoproductions.liveAgents.length ? 0 : 1);
}

// ---------- the client side
const send = (msg) => process.stdout.write(JSON.stringify(msg) + "\n");
readline.createInterface({ input: process.stdin }).on("line", async (line) => {
  let msg; try { msg = JSON.parse(line); } catch { return; }
  const { id, method, params } = msg;
  if (id === undefined) return;                                   // notifications
  try {
    let result;
    if (method === "initialize") {
      result = { protocolVersion: params?.protocolVersion || "2025-06-18", capabilities: { tools: { listChanged: false } },
                 serverInfo: { name: "lindobe-ae-mcp", version: VERSION },
                 instructions: "Adobe After Effects under LinDobe (Wine). ae_* tools: kumoproductions (use ae_catalog, then ae_do; " +
                   "batch several operations in one batch.run). Other tools: a-y-ibrahim. Paths are Linux paths. " +
                   "If calls time out, call lindobe_ae_status." };
    } else if (method === "tools/list") result = { tools: await listTools() };
    else if (method === "tools/call") result = await callTool(params.name, params.arguments);
    else if (method === "ping") result = {};
    else return send({ jsonrpc: "2.0", id, error: { code: -32601, message: "Method not found: " + method } });
    send({ jsonrpc: "2.0", id, result });
  } catch (e) {
    send(e.rpc ? { jsonrpc: "2.0", id, error: e.rpc } : { jsonrpc: "2.0", id, result: { content: [{ type: "text", text: String(e.message || e) }], isError: true } });
  }
});
process.stdin.on("end", () => { for (const c of children) c.proc?.kill(); process.exit(0); });
