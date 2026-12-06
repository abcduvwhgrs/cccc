// Exp 11a: TCP Arithmetic Calculator - CLIENT
// g++ 11a_client.cpp -o 11a_client.exe -lws2_32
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
    a.sin_port = htons(5003);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    string x, op, y;
    cout << "Enter expression (example 5 + 3): ";
    cin >> x >> op >> y;

    string msg = x + " " + op + " " + y;
    send(s, msg.c_str(), msg.size(), 0);

    char buf[100] = {};
    recv(s, buf, 99, 0);
    cout << "Server: " << buf << "\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
