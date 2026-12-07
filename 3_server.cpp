// Experiment 3:
// Write a program for error detection and correction for 7/8 bits ASCII codes using Hamming Codes or CRC.
// Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 3 (socket version, for Wireshark): Hamming - SERVER (receiver)
// Receives 11-bit Hamming code, finds and corrects error, gets character back
// g++ 3_server.cpp -o 3_server.exe -lws2_32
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
    a.sin_port = htons(6003);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);

    char buf[100] = {};
    recv(c, buf, 99, 0);
    cout << "Received code: " << buf << "\n";

    int h[12];
    for (int i = 1; i <= 11; i++) h[i] = buf[i - 1] - '0';

    int errorPos = 0;
    for (int p = 1; p <= 8; p *= 2)
    {
        int x = 0;
        for (int i = 1; i <= 11; i++)
            if (i & p) x ^= h[i];
        if (x) errorPos += p;
    }
    if (errorPos) h[errorPos] ^= 1;

    int pos[7] = {3, 5, 6, 7, 9, 10, 11};
    int value = 0;
    for (int i = 0; i < 7; i++) value = value * 2 + h[pos[i]];

    string result = "Error position: " + to_string(errorPos) +
                    ", Character: " + char(value);
    cout << result << "\n";
    send(c, result.c_str(), result.size(), 0);

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
