// Spreads in InDesign from C#: their type has a function with decimal defaults, which made the whole type unreadable.
using System; using System.Reflection;
static class P {
    static object Get(object o, string n, params object[] a) { return o.GetType().InvokeMember(n, BindingFlags.GetProperty, null, o, a); }
    [STAThread] static int Main() {
        try {
            dynamic app = Activator.CreateInstance(Type.GetTypeFromProgID("InDesign.Application"));
            dynamic doc = app.Documents.Add();
            dynamic spread = doc.Spreads.Item(1);
            Console.WriteLine("spread name {0}, pages {1}", spread.Name, spread.Pages.Count);
            spread.CreateGuides(3, 2);
            Console.WriteLine("guides after CreateGuides(3, 2): {0}", doc.Guides.Count);
            spread.CreateGuides(NumberOfRows: 2, RemoveExisting: true);
            Console.WriteLine("guides after CreateGuides(NumberOfRows: 2, RemoveExisting: true): {0}", doc.Guides.Count);
            dynamic master = doc.MasterSpreads.Item(1); Console.WriteLine("parent page {0}", master.Name);
            dynamic frame = doc.Pages.Item(1).TextFrames.Add(); frame.GeometricBounds = new object[] { "20mm", "20mm", "60mm", "150mm" }; frame.Contents = "Abc";
            frame.ParentStory.Characters.Item(1).PointSize = 40;
            Console.WriteLine("first character \"{0}\" {1} pt", frame.ParentStory.Characters.Item(1).Contents, frame.ParentStory.Characters.Item(1).PointSize);
            object outlines = frame.CreateOutlines();
            Console.WriteLine("outlines: {0}", outlines is Array ? ((Array)outlines).Length + " item(s)" : outlines);
            doc.Close(1852776480); // idNo
            Console.WriteLine("closed, documents open: {0}", app.Documents.Count);
            return 0;
        } catch (Exception e) { Console.WriteLine("{0}: {1}", e.GetType().Name, e.Message.Split('\n')[0]); return 1; }
    }
}
