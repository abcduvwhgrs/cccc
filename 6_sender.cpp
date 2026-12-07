// Experiment 6:
// Write a program to simulate Go back N of Sliding Window Protocol in peer to peer mode and
// demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 6 (socket version, for Wireshark): Go-Back-N - SENDER
// g++ 6_sender.cpp -o 6_sender.exe -lws2_32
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
    a.sin_port = htons(6006);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    int n, w2;
    cout << "Enter number of frames: ";
    cin >> n;
    cout << "Enter window size: ";
    cin >> w2;

    int base = 0;
    while (base < n)
    {
        int acked = base;
        int end = min(base + w2, n);

        for (int i = base; i < end; i++)
        {
            string f = to_string(i);
            send(s, f.c_str(), f.size(), 0);

            char buf[100] = {};
            recv(s, buf, 99, 0);
            cout << "Sent Frame " << i << " -> " << buf << "\n";

            if (string(buf) == "ACK") acked = i + 1;
        }

        if (acked < end)
            cout << "Timeout! Go back to Frame " << acked << "\n";
        base = acked;
    }

    cout << "All frames sent!\n";
    closesocket(s);
    WSACleanup();
    return 0;
}
