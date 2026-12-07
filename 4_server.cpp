// Experiment 4:
// Write a program for error detection and correction using CRC.
// Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 4 (socket version, for Wireshark): CRC - SERVER (receiver)
// Receives "codeword key" and checks the remainder
// g++ 4_server.cpp -o 4_server.exe -lws2_32
#include <iostream>
#include <sstream>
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
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);

    char buf[200] = {};
    recv(c, buf, 199, 0);

    string codeword, key;
    stringstream in(buf);
    in >> codeword >> key;
    cout << "Codeword: " << codeword << "  Key: " << key << "\n";

    string rem = divide(codeword, key);
    string result = "Remainder " + rem +
        (rem.find('1') != string::npos ? " -> Error detected" : " -> No error");
    cout << result << "\n";
    send(c, result.c_str(), result.size(), 0);

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
