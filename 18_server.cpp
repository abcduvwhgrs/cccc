// Experiment 18:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for Multithreaded chat.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
//
// Exp 18: TCP Multithreaded chat - SERVER
// Each client gets its own thread. Messages are sent to all other clients.
// g++ 18_server.cpp -o 18_server.exe -lws2_32
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET clients[10];
int total = 0;

DWORD WINAPI handle(LPVOID arg)
{
    SOCKET c = (SOCKET)arg;
    char buf[1024];
    int n;
    while ((n = recv(c, buf, 1023, 0)) > 0)
    {
        buf[n] = '\0';
        cout << buf << "\n";
        for (int i = 0; i < total; i++)      // send to everyone else
            if (clients[i] != c)
                send(clients[i], buf, n, 0);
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
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 10);
    cout << "Chat server started...\n";

    while (total < 10)
    {
        SOCKET c = accept(s, NULL, NULL);
        clients[total++] = c;
        cout << "Client " << total << " joined\n";
        CreateThread(NULL, 0, handle, (LPVOID)c, 0, NULL);   // new thread
    }

    Sleep(INFINITE);     // keep server running
    return 0;
}
