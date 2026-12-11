// wine-paths.mjs: preloaded (node --import) into the upstream After Effects MCP servers when they run on Linux
// against After Effects under Wine. After Effects reports Windows paths (C:\users\...\x.png, Z:\m2\...); the
// servers then open those files with Node on Linux. Every Windows drive path that reaches fs, child_process or
// path.resolve is mapped to the Linux file through the prefix's dosdevices links (c: -> drive_c, z: -> /).
// Linux paths pass unchanged. Nothing else is touched.
import fs from "node:fs";
import path from "node:path";
import cp from "node:child_process";
import { syncBuiltinESMExports } from "node:module";

const prefix = process.env.WINEPREFIX || path.join(process.env.HOME || "", ".wine");
const drives = {};
try {
  for (const d of fs.readdirSync(path.join(prefix, "dosdevices"))) {
    if (!/^[a-z]:$/i.test(d)) continue;
    try { drives[d[0].toLowerCase()] = fs.realpathSync(path.join(prefix, "dosdevices", d)); } catch {}
  }
} catch {}
if (!drives.z) drives.z = "/";

const DRIVE = /^([A-Za-z]):[\\/]/;
export function toLinux(p) {
  if (typeof p !== "string") return p;
  const m = DRIVE.exec(p);
  if (!m || !drives[m[1].toLowerCase()]) return p;
  return path.posix.join(drives[m[1].toLowerCase()], p.slice(3).replace(/\\/g, "/"));
}
const mapArg = (a) => (typeof a === "string" ? toLinux(a) : a instanceof URL ? a : a);

function wrap(obj, names, positions = [0]) {
  for (const n of names) {
    const orig = obj[n];
    if (typeof orig !== "function" || orig.__winePaths) continue;
    const w = function (...args) {
      for (const i of positions) if (i < args.length) args[i] = mapArg(args[i]);
      return orig.apply(this, args);
    };
    w.__winePaths = true;
    obj[n] = w;
  }
}
const one = ["readFileSync", "readFile", "writeFileSync", "writeFile", "appendFileSync", "appendFile", "existsSync",
  "statSync", "lstatSync", "stat", "lstat", "accessSync", "access", "openSync", "open", "readdirSync", "readdir",
  "mkdirSync", "mkdir", "unlinkSync", "unlink", "rmSync", "rm", "rmdirSync", "rmdir", "createReadStream",
  "createWriteStream", "realpathSync", "realpath", "chmodSync", "chmod", "utimesSync", "utimes", "truncateSync",
  "opendirSync", "opendir", "watch", "watchFile"];
const two = ["renameSync", "rename", "copyFileSync", "copyFile", "cpSync", "cp", "linkSync", "symlinkSync"];
wrap(fs, one); wrap(fs, two, [0, 1]);
wrap(fs.promises, ["readFile", "writeFile", "appendFile", "stat", "lstat", "access", "open", "readdir", "mkdir",
  "unlink", "rm", "rmdir", "realpath", "chmod", "utimes", "truncate", "opendir"]);
wrap(fs.promises, ["rename", "copyFile", "cp", "link", "symlink"], [0, 1]);

// child_process: the program and each string argument (ffmpeg input, aerender -project ...)
for (const n of ["spawn", "spawnSync", "execFile", "execFileSync"]) {
  const orig = cp[n];
  cp[n] = function (file, args, ...rest) {
    file = toLinux(file);
    if (Array.isArray(args)) args = args.map(mapArg);
    return orig.call(this, file, args, ...rest);
  };
}

// path: a drive path is absolute; resolve() keeps it instead of joining it to the cwd
const posixResolve = path.resolve, posixIsAbs = path.isAbsolute;
path.resolve = function (...parts) {
  let last = -1;
  for (let i = parts.length - 1; i >= 0; i--) if (typeof parts[i] === "string" && DRIVE.test(parts[i])) { last = i; break; }
  if (last < 0) return posixResolve.apply(this, parts);
  for (let i = parts.length - 1; i > last; i--) if (typeof parts[i] === "string" && parts[i].startsWith("/")) return posixResolve.apply(this, parts.slice(i));
  return path.posix.join(parts[last].replace(/\\/g, "/"), ...parts.slice(last + 1));
};
path.isAbsolute = (p) => (typeof p === "string" && DRIVE.test(p)) || posixIsAbs(p);
syncBuiltinESMExports();
