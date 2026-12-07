// Experiment 11:
// Write a program using TCP Berkeley socket primitives for wired /wireless network for following.
// Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.
// a. Calculator (Arithmetic)
// b. Calculator (Trigonometry)
//
// Exp 11b: TCP Trigonometry Calculator - SERVER
// g++ 11b_server.cpp -o 11b_server.exe -lws2_32
#include <iostream>
#include <sstream>
#include <cmath>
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
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "Waiting for client...\n";
    SOCKET c = accept(s, NULL, NULL);

    char buf[100] = {};
    recv(c, buf, 99, 0);
    cout << "Received: " << buf << "\n";

    string fn;
    double deg;
    stringstream in(buf);
    in >> fn >> deg;

    double rad = deg * 3.14159265 / 180;
    double r = 0;
    if (fn == "sin") r = sin(rad);
    else if (fn == "cos") r = cos(rad);
    else if (fn == "tan") r = tan(rad);

    stringstream out;
    out << fn << "(" << deg << ") = " << r;
    string ans = out.str();
    send(c, ans.c_str(), ans.size(), 0);

    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
