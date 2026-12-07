// Experiment 10:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Say Hello to Each other
// b. File transfer
//
// Exp 10a: TCP Say Hello - CLIENT
// g++ 10a_client.cpp -o 10a_client.exe -lws2_32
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
    a.sin_port = htons(5001);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");   // server IP

    connect(s, (sockaddr*)&a, sizeof(a));

    string msg = "Hello from Client!";
    send(s, msg.c_str(), msg.size(), 0);

    char buf[1024] = {};
    recv(s, buf, 1023, 0);
    cout << "Server: " << buf << "\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
