// Experiment 3:
// Write a program for error detection and correction for 7/8 bits ASCII codes using Hamming Codes or CRC.
// Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 3 (socket version, for Wireshark): Hamming - CLIENT (sender)
// g++ 3_client.cpp -o 3_client.exe -lws2_32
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
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    char ch;
    cout << "Enter a character: ";
    cin >> ch;

    int h[12] = {0};
    int pos[7] = {3, 5, 6, 7, 9, 10, 11};
    for (int i = 0; i < 7; i++)
        h[pos[i]] = (ch >> (6 - i)) & 1;

    for (int p = 1; p <= 8; p *= 2)
        for (int i = 1; i <= 11; i++)
            if ((i & p) && i != p)
                h[p] ^= h[i];

    int e;
    cout << "Bit position to flip (0 = no error): ";
    cin >> e;
    if (e >= 1 && e <= 11) h[e] ^= 1;

    string code = "";
    for (int i = 1; i <= 11; i++) code += char('0' + h[i]);
    cout << "Sending: " << code << "\n";
    send(s, code.c_str(), code.size(), 0);

    char buf[100] = {};
    recv(s, buf, 99, 0);
    cout << "Server: " << buf << "\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
