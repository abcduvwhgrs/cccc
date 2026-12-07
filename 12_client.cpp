// Experiment 12:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Audio file transfer
// b. Video file transfer
//
// Exp 12: TCP Audio / Video file transfer - CLIENT (sends)
// g++ 12_client.cpp -o 12_client.exe -lws2_32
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
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    string name;
    cout << "Enter audio/video file to send (example song.mp3): ";
    cin >> name;

    ifstream file(name.c_str(), ios::binary);
    if (!file) { cout << "File not found\n"; return 0; }

    connect(s, (sockaddr*)&a, sizeof(a));

    char buf[4096];
    long long total = 0;
    while (file.read(buf, 4096) || file.gcount() > 0)
    {
        send(s, buf, file.gcount(), 0);
        total += file.gcount();
    }
    file.close();

    cout << "Sent " << total << " bytes\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
