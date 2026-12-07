// Experiment 18:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for Multithreaded chat.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
//
// Exp 18: TCP Multithreaded chat - CLIENT
// One thread receives, main thread sends. Run 2 or more clients.
// g++ 18_client.cpp -o 18_client.exe -lws2_32
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

DWORD WINAPI receive(LPVOID arg)
{
    SOCKET s = (SOCKET)arg;
    char buf[1024];
    int n;
    while ((n = recv(s, buf, 1023, 0)) > 0)
    {
        buf[n] = '\0';
        cout << buf << "\n";
    }
    return 0;
}

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_port = htons(5007);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&a, sizeof(a));

    string name;
    cout << "Enter your name: ";
    getline(cin, name);

    CreateThread(NULL, 0, receive, (LPVOID)s, 0, NULL);

    string msg;
    while (getline(cin, msg))
    {
        if (msg == "exit") break;
        msg = name + ": " + msg;
        send(s, msg.c_str(), msg.size(), 0);
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
