// Experiment 13:
// Write a program using UDP Berkeley Sockets for wired/wireless network to enable file transfer
// (Script, Text, Audio and Video one file each) between two machines.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
//
// Exp 13: UDP file transfer (script, text, audio, video) - RECEIVER
// For each file: first packet = file name, then data packets, last packet = "END"
// g++ 13_receiver.cpp -o 13_receiver.exe -lws2_32
#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_port = htons(5006);
    a.sin_addr.s_addr = INADDR_ANY;
    bind(s, (sockaddr*)&a, sizeof(a));

    // bigger receive buffer so fast packets are not dropped
    int size = 8 * 1024 * 1024;
    setsockopt(s, SOL_SOCKET, SO_RCVBUF, (char*)&size, sizeof(size));

    cout << "UDP receiver waiting on port 5006...\n";
    char buf[1024];

    for (int f = 0; f < 4; f++)        // 4 files
    {
        int n = recvfrom(s, buf, 1023, 0, NULL, NULL);
        buf[n] = '\0';
        string name = "recv_" + string(buf);
        ofstream file(name.c_str(), ios::binary);

        while (true)
        {
            n = recvfrom(s, buf, 1024, 0, NULL, NULL);
            if (n == 3 && memcmp(buf, "END", 3) == 0) break;
            file.write(buf, n);
        }
        file.close();
        cout << "Received " << name << "\n";
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
