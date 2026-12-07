// Experiment 10:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Say Hello to Each other
// b. File transfer
//
// Exp 10a: TCP Say Hello - SERVER
// g++ 10a_server.cpp -o 10a_server.exe -lws2_32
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
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);

    char buf[1024] = {};
    recv(c, buf, 1023, 0);
    cout << "Client: " << buf << "\n";

    string reply = "Hello from Server!";
    send(c, reply.c_str(), reply.size(), 0);

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
