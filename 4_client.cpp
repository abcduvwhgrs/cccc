// Experiment 4:
// Write a program for error detection and correction using CRC.
// Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 4 (socket version, for Wireshark): CRC - CLIENT (sender)
// g++ 4_client.cpp -o 4_client.exe -lws2_32
#include <iostream>
#include <winsock2.h>
using namespace std;

string divide(string data, string key)
{
    for (int i = 0; i + key.length() <= data.length(); i++)
        if (data[i] == '1')
            for (int j = 0; j < key.length(); j++)
                data[i + j] = (data[i + j] == key[j]) ? '0' : '1';
    return data.substr(data.length() - key.length() + 1);
}

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_port = htons(6004);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    string data, key;
    cout << "Enter data: ";
    cin >> data;
    cout << "Enter key: ";
    cin >> key;

    string crc = divide(data + string(key.length() - 1, '0'), key);
    string codeword = data + crc;
    cout << "CRC: " << crc << "  Codeword: " << codeword << "\n";

    int e;
    cout << "Bit position to flip (0 = no error): ";
    cin >> e;
    if (e >= 1 && e <= codeword.length())
        codeword[e - 1] = (codeword[e - 1] == '0') ? '1' : '0';

    string msg = codeword + " " + key;
    send(s, msg.c_str(), msg.size(), 0);

    char buf[200] = {};
    recv(s, buf, 199, 0);
    cout << "Server: " << buf << "\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
