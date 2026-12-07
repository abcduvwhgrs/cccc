// Experiment 7:
// Write a program to simulate Selective Repeat Modes of Sliding Window Protocol in peer to peer mode and
// demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 7 (socket version, for Wireshark): Selective Repeat - SENDER
// g++ 7_sender.cpp -o 7_sender.exe -lws2_32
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
    a.sin_port = htons(6007);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    int n, w2;
    cout << "Enter number of frames: ";
    cin >> n;
    cout << "Enter window size: ";
    cin >> w2;

    bool ack[100] = {false};
    int base = 0;

    while (base < n)
    {
        int end = min(base + w2, n);

        for (int i = base; i < end; i++)
        {
            if (ack[i]) continue;          // send only frames not yet ACKed

            string f = to_string(i);
            send(s, f.c_str(), f.size(), 0);

            char buf[100] = {};
            recv(s, buf, 99, 0);
            cout << "Sent Frame " << i << " -> " << buf << "\n";

            if (string(buf) == "ACK") ack[i] = true;
        }

        while (base < n && ack[base]) base++;

        if (base < end)
            cout << "Timeout! Resending only Frame " << base << "\n";
    }

    cout << "All frames sent!\n";
    closesocket(s);
    WSACleanup();
    return 0;
}
