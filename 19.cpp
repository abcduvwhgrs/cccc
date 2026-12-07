// Experiment 19:
// Write a program using UDP Berkeley socket primitives for wired /wireless network for Multithreaded chat.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
//
// Exp 19: UDP Multithreaded chat (peer to peer)
// Run twice:  window 1 -> my port 6001, peer port 6002
//             window 2 -> my port 6002, peer port 6001
// g++ 19.cpp -o 19.exe -lws2_32
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET s;

DWORD WINAPI receive(LPVOID)
{
    char buf[1024];
    while (true)
    {
        int n = recvfrom(s, buf, 1023, 0, NULL, NULL);
        if (n <= 0) break;
        buf[n] = '\0';
        cout << "Friend: " << buf << "\n";
    }
    return 0;
}

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int myPort, peerPort;
    string peerIP;
    cout << "My port: ";
    cin >> myPort;
    cout << "Peer IP (127.0.0.1 for same PC): ";
    cin >> peerIP;
    cout << "Peer port: ";
    cin >> peerPort;
    cin.ignore();

    s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in me = {};
    me.sin_family = AF_INET;
    me.sin_port = htons(myPort);
    me.sin_addr.s_addr = INADDR_ANY;
    bind(s, (sockaddr*)&me, sizeof(me));

    sockaddr_in peer = {};
    peer.sin_family = AF_INET;
    peer.sin_port = htons(peerPort);
    peer.sin_addr.s_addr = inet_addr(peerIP.c_str());

    CreateThread(NULL, 0, receive, NULL, 0, NULL);

    string msg;
    cout << "Start chatting (exit to quit)\n";
    while (getline(cin, msg))
    {
        if (msg == "exit") break;
        sendto(s, msg.c_str(), msg.size(), 0, (sockaddr*)&peer, sizeof(peer));
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
