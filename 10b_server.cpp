// Experiment 10:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Say Hello to Each other
// b. File transfer
//
// Exp 10b: TCP File transfer - SERVER (receives file)
// g++ 10b_server.cpp -o 10b_server.exe -lws2_32
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_port = htons(5002);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "Waiting for file...\n";
    SOCKET c = accept(s, NULL, NULL);

    ofstream file("received.txt", ios::binary);
    char buf[1024];
    int n;
    while ((n = recv(c, buf, 1024, 0)) > 0)
        file.write(buf, n);
    file.close();

    cout << "File received as received.txt\n";

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
