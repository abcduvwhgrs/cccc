// Experiment 5:
// Write a program to simulate One Bit ARQ of Sliding Window Protocol in peer to peer mode and
// demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 5 (socket version, for Wireshark): Stop and Wait - RECEIVER
// Replies ACK for each frame, or LOST once for the chosen frame
// g++ 5_receiver.cpp -o 5_receiver.exe -lws2_32
#include <iostream>
#include <cstdlib>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_port = htons(6005);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);

    int lost;
    cout << "Enter frame to lose (-1 for none): ";
    cin >> lost;
    bool dropped = false;

    cout << "Waiting for sender...\n";
    SOCKET c = accept(s, NULL, NULL);

    char buf[100];
    int n;
    while ((n = recv(c, buf, 99, 0)) > 0)
    {
        buf[n] = '\0';
        int f = atoi(buf);
        string reply;

        if (f == lost && !dropped) { reply = "LOST"; dropped = true; }
        else reply = "ACK";

        cout << "Frame " << f << " -> " << reply << "\n";
        send(c, reply.c_str(), reply.size(), 0);
    }

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
