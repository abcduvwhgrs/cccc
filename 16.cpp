// Experiment 16:
// Write a program for DNS lookup. Given an IP address as input, it should return URL and vice Versa.
//
// Exp 16: DNS lookup (URL -> IP and IP -> URL)
// g++ 16.cpp -o 16.exe -lws2_32
// Try: google.com   and   8.8.8.8
#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    string input;
    cout << "Enter URL or IP: ";
    cin >> input;

    unsigned long ip = inet_addr(input.c_str());

    if (ip != INADDR_NONE)
    {
        // IP -> name
        hostent* h = gethostbyaddr((char*)&ip, 4, AF_INET);
        if (h) cout << "Host name: " << h->h_name << "\n";
        else   cout << "Not found\n";
    }
    else
    {
        // name -> IP
        hostent* h = gethostbyname(input.c_str());
        if (!h) cout << "Not found\n";
        else
            for (int i = 0; h->h_addr_list[i] != NULL; i++)
                cout << "IP: " << inet_ntoa(*(in_addr*)h->h_addr_list[i]) << "\n";
    }

    WSACleanup();
    return 0;
}
