// Experiment 5:
// Write a program to simulate One Bit ARQ of Sliding Window Protocol in peer to peer mode and
// demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 5 (socket version, for Wireshark): Stop and Wait - SENDER
// g++ 5_sender.cpp -o 5_sender.exe -lws2_32
#include <iostream>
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
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    int n;
    cout << "Enter number of frames: ";
    cin >> n;

    int i = 0;
    while (i < n)
    {
        string f = to_string(i);
        send(s, f.c_str(), f.size(), 0);
        cout << "Sent Frame " << i << " (seq " << i % 2 << ")";

        char buf[100] = {};
        recv(s, buf, 99, 0);

        if (string(buf) == "ACK")
        {
            cout << " -> ACK received\n";
            i++;
        }
        else
            cout << " -> LOST, timeout, resending\n";
    }

    cout << "All frames sent!\n";
    closesocket(s);
    WSACleanup();
    return 0;
}
