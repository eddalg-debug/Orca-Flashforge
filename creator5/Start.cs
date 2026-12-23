// AGPL-3.0
using System;
using System.Diagnostics;
using System.IO;
using System.Windows.Forms;
using System.Threading;
class Start {
 static bool Safe(string path) {
   return Directory.Exists(path) && (File.GetAttributes(path)&FileAttributes.ReparsePoint)==0;
 }
 static void Make(string path) {
   Directory.CreateDirectory(path);
   if(!Safe(path)) throw new IOException("Unsafe directory: "+path);
 }
 public static int Import(string source,string data) {
   Make(data);
   string marker=Path.Combine(data,".creator5-import-v1");
   if(File.Exists(marker)) return -1;
   int count=0;
   string dest=Path.Combine(data,"user");
   Make(dest);
   if(Safe(source)) foreach(string account in Directory.GetDirectories(source)) {
     if(!Safe(account)) continue;
     string name=Path.GetFileName(account);
     foreach(string kind in new[]{"machine","process","filament","printer","print"}) {
       string folder=Path.Combine(account,kind);
       if(!Safe(folder)) continue;
       string target=Path.Combine(dest,name); Make(target);
       target=Path.Combine(target,kind); Make(target);
       foreach(string file in Directory.GetFiles(folder)) {
         if(!String.Equals(Path.GetExtension(file),".json",StringComparison.OrdinalIgnoreCase) ||
            (File.GetAttributes(file)&FileAttributes.ReparsePoint)!=0) continue;
         string to=Path.Combine(target,Path.GetFileName(file));
         if(File.Exists(to)) continue;
         string temp=to+"."+Guid.NewGuid()+".tmp";
         try { File.Copy(file,temp,false); File.Move(temp,to); count++; }
         finally { if(File.Exists(temp)) File.Delete(temp); }
       }
     }
   }
   File.WriteAllText(marker,"Imported "+count+" local presets on "+DateTime.UtcNow.ToString("o"));
   return count;
 }
 [STAThread] static int Main() {
  try {
   string root=AppDomain.CurrentDomain.BaseDirectory;
   string exe=Path.Combine(root,File.ReadAllText(Path.Combine(root,"gui-path.txt")).Trim());
   string dir=Path.GetDirectoryName(exe);
   string data=Path.Combine(dir,"data_dir");
   if(!File.Exists(exe)) throw new FileNotFoundException(exe);
   int n;
   using(var gate=new Mutex(false,@"Local\Creator5MixedProfileImportV1")) {
     try { gate.WaitOne(); } catch(AbandonedMutexException) {}
     try { n=Import(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),"Orca-Flashforge","user"),data); }
     finally { gate.ReleaseMutex(); }
   }
   if(n>=0) MessageBox.Show("Copied "+n+" local presets into "+data+".\nSelect the Creator 5 in setup. Account profiles stay in their original account folders. Keep cloud preset sync off for independent changes.","Creator 5 Mixed");
   Process.Start(new ProcessStartInfo(exe,"--datadir \""+data+"\""){WorkingDirectory=dir,UseShellExecute=false});
   return 0;
  } catch(Exception e) { MessageBox.Show(e.Message+"\nLaunch stopped to protect your profiles.","Creator 5 Mixed");return 1; }
 }
}