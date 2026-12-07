// Experiment 12:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Audio file transfer
// b. Video file transfer
//
// Exp 12: TCP Audio / Video file transfer - SERVER (receives)
// 12a: client sends song.mp3   12b: client sends video.mp4
// g++ 12_server.cpp -o 12_server.exe -lws2_32
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_port = htons(5005);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);

    string name;
    cout << "Save received file as (example recv.mp3 or recv.mp4): ";
    cin >> name;

    cout << "Waiting for file...\n";
    SOCKET c = accept(s, NULL, NULL);

    ofstream file(name.c_str(), ios::binary);
    char buf[4096];
    int n;
    long long total = 0;
    while ((n = recv(c, buf, 4096, 0)) > 0)
    {
        file.write(buf, n);
        total += n;
    }
    file.close();

    cout << "Received " << total << " bytes into " << name << "\n";

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
