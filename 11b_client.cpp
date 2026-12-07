// Experiment 11:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Calculator (Arithmetic)
// b. Calculator (Trigonometry)
//
// Exp 11b: TCP Trigonometry Calculator - CLIENT
// g++ 11b_client.cpp -o 11b_client.exe -lws2_32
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
    a.sin_port = htons(5004);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    string fn, deg;
    cout << "Enter function (sin/cos/tan) and angle (example sin 30): ";
    cin >> fn >> deg;

    string msg = fn + " " + deg;
    send(s, msg.c_str(), msg.size(), 0);

    char buf[100] = {};
    recv(s, buf, 99, 0);
    cout << "Server: " << buf << "\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
