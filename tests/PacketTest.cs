using System;
using System.Net;
using System.Net.Sockets;
class PacketTest {
  static void Main(){
    if(!Packet.Valid(new byte[]{76,86,77,33,1,7,1})||Packet.Valid(Packet.Hello))throw new Exception();
    using(UdpClient sender=new UdpClient()){
      foreach(float x in new float[]{0,.05f,.25f,.70f,1.0f,0}){
        byte[] pkt=Packet.Level(x,100); sender.Send(pkt,pkt.Length,new IPEndPoint(IPAddress.Loopback,14211));
      }
    }
  }
}
