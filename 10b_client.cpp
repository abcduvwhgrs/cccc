// Experiment 10:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Say Hello to Each other
// b. File transfer
//
// Exp 10b: TCP File transfer - CLIENT (sends send.txt)
// g++ 10b_client.cpp -o 10b_client.exe -lws2_32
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
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    ifstream file("send.txt", ios::binary);
    char buf[1024];
    while (file.read(buf, 1024) || file.gcount() > 0)
        send(s, buf, file.gcount(), 0);
    file.close();

    cout << "File sent!\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
