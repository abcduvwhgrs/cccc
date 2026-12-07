// Experiment 17:
// Write a program to analyze following packet formats captured through Wireshark for wired Network.
// 1. Ethernet 2. IP 3. TCP 4. UDP
//
// Exp 17: Analyze Ethernet, IP, TCP, UDP headers from a Wireshark capture
// In Wireshark: File > Save As > type "Wireshark/tcpdump - pcap" (not pcapng)
// Capture on Wi-Fi or Ethernet (not loopback).
// g++ 17.cpp -o 17.exe
#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

unsigned char p[70000];

int get16(int i) { return (p[i] << 8) | p[i + 1]; }
unsigned int get32(int i) { return ((unsigned)get16(i) << 16) | get16(i + 2); }

int main()
{
    string name;
    cout << "Enter pcap file name: ";
    cin >> name;

    ifstream f(name.c_str(), ios::binary);
    if (!f) { cout << "File not found\n"; return 0; }

    f.read((char*)p, 24);              // skip pcap global header
    int count = 0;

    while (f.read((char*)p, 16) && count < 10)   // first 10 packets
    {
        int len = p[8] | (p[9] << 8) | (p[10] << 16) | (p[11] << 24);
        if (len > 65535) break;
        f.read((char*)p, len);
        count++;

        cout << "\n===== Packet " << count << " =====\n";

        // Ethernet: 14 bytes
        printf("Dest MAC  : %02x:%02x:%02x:%02x:%02x:%02x\n", p[0], p[1], p[2], p[3], p[4], p[5]);
        printf("Src MAC   : %02x:%02x:%02x:%02x:%02x:%02x\n", p[6], p[7], p[8], p[9], p[10], p[11]);
        printf("EtherType : 0x%04x\n", get16(12));
        if (get16(12) != 0x0800) continue;      // not IPv4

        // IP header starts at 14
        int ip = 14;
        int ihl = (p[ip] & 15) * 4;
        int proto = p[ip + 9];
        cout << "IP Version: " << (p[ip] >> 4) << "\n";
        cout << "Header Len: " << ihl << " bytes\n";
        cout << "Total Len : " << get16(ip + 2) << "\n";
        cout << "TTL       : " << (int)p[ip + 8] << "\n";
        cout << "Protocol  : " << proto << (proto == 6 ? " (TCP)" : proto == 17 ? " (UDP)" : "") << "\n";
        printf("Src IP    : %d.%d.%d.%d\n", p[ip + 12], p[ip + 13], p[ip + 14], p[ip + 15]);
        printf("Dest IP   : %d.%d.%d.%d\n", p[ip + 16], p[ip + 17], p[ip + 18], p[ip + 19]);

        int t = ip + ihl;      // TCP / UDP header start
        if (proto == 6)
        {
            cout << "TCP Src Port : " << get16(t) << "\n";
            cout << "TCP Dest Port: " << get16(t + 2) << "\n";
            cout << "Seq Number   : " << get32(t + 4) << "\n";
            cout << "Ack Number   : " << get32(t + 8) << "\n";
            int fl = p[t + 13];
            cout << "Flags        :";
            if (fl & 2)  cout << " SYN";
            if (fl & 16) cout << " ACK";
            if (fl & 8)  cout << " PSH";
            if (fl & 1)  cout << " FIN";
            cout << "\nWindow       : " << get16(t + 14) << "\n";
        }
        else if (proto == 17)
        {
            cout << "UDP Src Port : " << get16(t) << "\n";
            cout << "UDP Dest Port: " << get16(t + 2) << "\n";
            cout << "UDP Length   : " << get16(t + 4) << "\n";
        }
    }
    return 0;
}
