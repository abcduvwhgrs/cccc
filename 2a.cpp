// Exp 2a: Network commands
// g++ 2a.cpp -o 2a.exe
#include <iostream>
#include <cstdlib>
using namespace std;

int main()
{
    system("hostname");
    system("ipconfig /all");
    system("getmac");
    system("ping google.com");
    system("pathping -q 5 google.com");
    system("tracert google.com");
    system("nslookup google.com");
    system("arp -a");
    system("netstat -an");
    system("nbtstat -n");
    system("route print");
    system("nmap 127.0.0.1");   // only if nmap is installed
    return 0;
}
