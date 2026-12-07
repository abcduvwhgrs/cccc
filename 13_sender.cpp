// Experiment 13:
// Write a program using UDP Berkeley Sockets for wired/wireless network to enable file transfer
// (Script, Text, Audio and Video one file each) between two machines.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
//
// Exp 13: UDP file transfer (script, text, audio, video) - SENDER
// Keep 4 files in the same folder, e.g. script.py notes.txt song.mp3 video.mp4
// g++ 13_sender.cpp -o 13_sender.exe -lws2_32
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_port = htons(5006);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");   // receiver IP

    char buf[1024];

    for (int f = 0; f < 4; f++)
    {
        string name;
        cout << "Enter file " << f + 1 << " (script/text/audio/video): ";
        cin >> name;

        ifstream file(name.c_str(), ios::binary);
        if (!file) { cout << "File not found\n"; f--; continue; }

        // 1. send name
        sendto(s, name.c_str(), name.size(), 0, (sockaddr*)&a, sizeof(a));
        Sleep(10);

        // 2. send data in 1024-byte packets
        while (file.read(buf, 1024) || file.gcount() > 0)
        {
            sendto(s, buf, file.gcount(), 0, (sockaddr*)&a, sizeof(a));
            Sleep(1);        // slow down a little so UDP packets are not lost
        }
        file.close();

        // 3. send END
        Sleep(10);
        sendto(s, "END", 3, 0, (sockaddr*)&a, sizeof(a));
        cout << "Sent " << name << "\n";
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
