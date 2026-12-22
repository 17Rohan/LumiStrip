// LumiVU for Windows 10/11 and .NET Framework 4.x. No Spotify login or audio capture.
// The COM declarations below include unused slots to preserve Windows Core Audio ABI order.
using System;
using System.Diagnostics;
using System.Net;
using System.Net.Sockets;
using System.Drawing;
using System.Windows.Forms;
using System.Runtime.InteropServices;
using System.Collections.Generic;

[ComImport, Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")] class AudioDevices {}
[ComImport, Guid("A95664D2-9614-4F35-A746-DE8DB63617E6"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface IDevices {
  void Enumerate();
  void DefaultEndpoint(int direction,int role,out IDevice endpoint);
}
[ComImport, Guid("D666063F-1587-4E43-81F1-B948E807363F"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface IDevice {
  void Activate(ref Guid iid,int context,IntPtr args,[MarshalAs(UnmanagedType.IUnknown)]out object result);
}
[ComImport, Guid("77AA99A0-1BD6-484F-8BC7-2C654C9A9B6F"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface IManager {
  void AudioSessionControl();void SimpleVolume();void Enumerate(out ISessions sessions);
}
[ComImport, Guid("E2F5BB11-0570-40CA-ACDD-3AA01277DEE8"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface ISessions {
  void Count(out int n);
  void Session(int i,[MarshalAs(UnmanagedType.IUnknown)]out object session);
}
[ComImport, Guid("BFB7FF88-7239-4FC9-8FA2-07C950BE9C6D"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface ISession2 {
  void State(); void Name(); void SetName(); void Icon(); void SetIcon(); void Group(); void SetGroup();
  void Register(); void Unregister(); void Id(); void InstanceId(); void Pid(out uint pid);
}
[ComImport, Guid("C02216F6-8C67-4B5B-9D00-D008E73E0064"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface IMeter { void Peak(out float value); }

class SessionMeter : IDisposable {
  readonly List<IMeter> meters = new List<IMeter>();
  static void Release(object o){ if(o!=null && Marshal.IsComObject(o))Marshal.ReleaseComObject(o); }
  public void Dispose(){ foreach(var m in meters) Release(m); meters.Clear(); }
  public void Refresh(bool all){
    Dispose();
    IDevices devices=(IDevices)new AudioDevices();
    IDevice dev=null; object model=null; ISessions sessions=null;
    try {
      devices.DefaultEndpoint(0,1,out dev); // eRender, eMultimedia
      Guid g=(all?typeof(IMeter):typeof(IManager)).GUID;
      dev.Activate(ref g,23,IntPtr.Zero,out model);
      if(all){meters.Add((IMeter)model);model=null;return;}
      ((IManager)model).Enumerate(out sessions);
      int n;sessions.Count(out n);
      for(int i=0;i<n;i++){
        object item=null;
        try {
          sessions.Session(i,out item);uint pid; ((ISession2)item).Pid(out pid);
          if(pid==0)continue;
          using(Process proc=Process.GetProcessById((int)pid)){
            if(!String.Equals(proc.ProcessName,"Spotify",StringComparison.OrdinalIgnoreCase))continue;
          }
          meters.Add((IMeter)item);item=null;
        } catch(Exception){ /* May have closed between enumeration and lookup. */ }
        finally {Release(item);}
      }
    } finally {Release(sessions);Release(model);Release(dev);Release(devices);}
  }
  public float Read(){
    if(meters.Count==0)return -1;
    float result=0;
    foreach(var m in meters){float x;m.Peak(out x);result=Math.Max(result,x);}
    return result;
  }
}
static class Packet {
  public const int Port=4211;
  public static readonly byte[] Hello={76,86,77,63,1};
  public static bool Valid(byte[] p){return p.Length==7 && p[0]==76 && p[1]==86 && p[2]==77 && p[3]==33 && p[4]==1;}
  public static byte[] Level(float x,int gain){
    double v=Math.Min(1,Math.Max(0,(x-.002)*gain/100.0));
    return new byte[]{76,86,77,49,(byte)Math.Round(255*Math.Pow(v,.72))};
  }
}
class LumiVU : Form {
  readonly UdpClient udp=new UdpClient(0);
  readonly SessionMeter audio=new SessionMeter();
  readonly Timer timer=new Timer();
  readonly Stopwatch clock=Stopwatch.StartNew();
  long lastScan=-5000,lastPoll=-5000,lastReply=-5000;
  IPEndPoint target=null, manual=null;
  readonly Label network=new Label(), sound=new Label(), gainLabel=new Label();
  readonly TextBox address=new TextBox();
  readonly CheckBox mix=new CheckBox();
  readonly ProgressBar meter=new ProgressBar();
  readonly TrackBar gain=new TrackBar();
  readonly Button open=new Button(), pause=new Button();
  void Place(Control c,int x,int y,int w,int h,string title){
    c.SetBounds(x,y,w,h);c.Text=title;Controls.Add(c);
  }
  public LumiVU(bool startSmall){
    Text="LumiStrip   /   Wi-Fi music";
    Font=new Font("Segoe UI",10); ClientSize=new Size(456,368);
    StartPosition=FormStartPosition.CenterScreen;FormBorderStyle=FormBorderStyle.FixedSingle;MaximizeBox=false;
    var heading=new Label();heading.Font=new Font("Segoe UI",18,FontStyle.Bold);
    Place(heading,21,14,400,40,"LumiVU");
    Place(network,24,62,410,45,"Looking for LumiStrip on your Wi-Fi...");
    Place(address,24,109,174,32,"Auto");
    var find=new Button();Place(find,204,107,84,31,"Find");
    Place(open,294,107,138,31,"Open controls"); open.Enabled=false;
    Place(sound,24,157,414,26,"Reading Spotify Desktop...");
    Place(meter,24,187,408,18,"");meter.Maximum=255;meter.Style=ProgressBarStyle.Continuous;
    Place(gainLabel,24,221,120,31,"Gain 100%");
    gain.Minimum=10;gain.Maximum=400;gain.TickFrequency=50;gain.Value=100;
    Place(gain,131,213,300,43,"");
    Place(mix,24,263,407,26,"Use all desktop audio instead of Spotify only");
    Place(pause,24,310,408,36,"Pause sending");
    open.Click+=delegate{if(target!=null)Process.Start("http://"+target.Address.ToString()+"/");};
    find.Click+=delegate{
      string s=address.Text.Trim(); IPAddress ip; manual=null;
      if(s.Length>0 && !s.Equals("auto",StringComparison.OrdinalIgnoreCase)){
        if(!IPAddress.TryParse(s,out ip)||ip.AddressFamily!=AddressFamily.InterNetwork){
          MessageBox.Show("Enter the strip's IPv4 address or type Auto.");return;
        }
        manual=new IPEndPoint(ip,Packet.Port);
      }
      target=null;open.Enabled=false;lastPoll=-5000;
    };
    gain.ValueChanged+=delegate{gainLabel.Text="Gain "+gain.Value+"%";};
    mix.CheckedChanged+=delegate{audio.Dispose();lastScan=-5000;};
    pause.Click+=delegate{
      timer.Enabled=!timer.Enabled; pause.Text=timer.Enabled?"Pause sending":"Resume sending";
      if(!timer.Enabled){meter.Value=0;sound.Text="Sending paused";audio.Dispose();lastScan=-5000;}
    };
    FormClosed+=delegate{timer.Stop();audio.Dispose();udp.Close();};
    udp.EnableBroadcast=true;
    timer.Interval=32;timer.Tick+=TickFrame;timer.Start();
    if(startSmall)WindowState=FormWindowState.Minimized;
  }
  void TickFrame(object sender,EventArgs args){
    long now=clock.ElapsedMilliseconds;
    byte[] frame=Packet.Level(0,100);
    try {
      if(now-lastScan>2300){lastScan=now;audio.Refresh(mix.Checked);}
      float x=audio.Read();
      sound.Text=x<0?"Play Spotify Desktop on the default output.":(mix.Checked?"All Windows audio":"Spotify only")+(x>.002?"   /   playing":"   /   quiet");
      frame=Packet.Level(x,gain.Value);
    }catch(Exception){sound.Text="Check the default Windows playback device.";audio.Dispose();}
    meter.Value=frame[4];
    try {
      if(now-lastReply>4500){target=null;open.Enabled=false;network.Text="Searching on Wi-Fi. Enter the strip IP or leave Auto and click Find.";}
      if(now-lastPoll>1400){
        lastPoll=now;udp.Send(Packet.Hello,5,target??manual??new IPEndPoint(IPAddress.Broadcast,Packet.Port));
      }
      for(int i=0;i<10 && udp.Available>0;i++){
        IPEndPoint from=new IPEndPoint(IPAddress.Any,0);
        byte[] r=udp.Receive(ref from);
        if(!Packet.Valid(r)||from.Port!=Packet.Port || (manual!=null && !from.Equals(manual)) || (target!=null && !from.Equals(target)))continue;
        target=from; lastReply=now;open.Enabled=true;
        network.Text="LumiStrip at "+from.Address+"\n"+((r[5]==7||r[5]==8)&&r[6]==1?"Wi-Fi meter active":"Open controls and select Music, then VU meter.");
      }
      if(target!=null)udp.Send(frame,frame.Length,target);
    }catch(SocketException){network.Text="Check Wi-Fi and allow LumiVU on private networks.";}
  }
  [STAThread] static void Main(string[] args){
    Application.EnableVisualStyles();Application.SetCompatibleTextRenderingDefault(false);
    Application.Run(new LumiVU(Array.IndexOf(args,"--minimized")>=0));
  }
}
