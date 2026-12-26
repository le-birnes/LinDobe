// .NET and COM without an Adobe app: starts, late binding by "dynamic" and by InvokeMember, a COM call with an array,
// events between threads, a named mutex, reading a file and a thread pool job. One line per step.
using System;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Threading;

static class P
{
    static void Step(string name, Func<object> f)
    {
        try { Console.WriteLine("{0,-26} {1}", name, f()); }
        catch (Exception e) { Exception i = e.InnerException ?? e; Console.WriteLine("{0,-26} FAILED {1}: {2}", name, i.GetType().Name, i.Message); }
    }

    [STAThread]
    static int Main(string[] args)
    {
        Step("runtime", () => Environment.Version + (IntPtr.Size == 8 ? " 64 bit" : " 32 bit"));
        Type t = Type.GetTypeFromProgID("Scripting.Dictionary");
        Step("type from ProgID", () => t != null ? "ok" : "null");
        Step("dynamic", () => { dynamic d = Activator.CreateInstance(t); d.Add("a", 1); d.Add("b", "two"); return d.Count + " " + d.Item("b"); });
        Step("InvokeMember", () => { object d = Activator.CreateInstance(t);
            t.InvokeMember("Add", BindingFlags.InvokeMethod, null, d, new object[] { "k", 5 });
            return t.InvokeMember("Count", BindingFlags.GetProperty, null, d, null); });
        Step("exception from COM", () => { dynamic d = Activator.CreateInstance(t); d.Add("a", 1); try { d.Add("a", 2); return "no exception"; } catch (COMException e) { return "COMException 0x" + e.ErrorCode.ToString("x8"); } catch (ArgumentException e) { return "ArgumentException"; } });
        Step("release", () => { object d = Activator.CreateInstance(t); return Marshal.ReleaseComObject(d); });
        Step("thread pool", () => { var ev = new ManualResetEvent(false); int r = 0; ThreadPool.QueueUserWorkItem(o => { r = 42; ev.Set(); }); return ev.WaitOne(5000) ? r : -1; });
        Step("named mutex", () => { bool n; using (var m = new Mutex(false, "lindobe-net-test", out n)) return n; });
        Step("file", () => { string p = Path.GetTempFileName(); File.WriteAllText(p, "x\u00e4\u20ac"); string s = File.ReadAllText(p); File.Delete(p); return s.Length; });
        Step("garbage collection", () => { GC.Collect(); GC.WaitForPendingFinalizers(); return "ok"; });
        return 0;
    }
}
