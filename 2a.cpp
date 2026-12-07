// Experiment 2:
// Setting up small computer networks and Hands on networking commands:
// a) Set up a small wired and wireless network of 2 to 4 computers using Hub/Switch/Access point.
//    It includes installation of LAN Cards, Preparation of Cables/ Installation and Configuration of
//    Access Point, Assigning unique IP addresses and use of ping utility. Hands on for network commands -
//    ping, pathping, ipconfig/ifconfig, arp, netstat, nbtstat, nslookup, route, traceroute/tracert, nmap.
// b) Switch and Router Configuration using Cisco Packet Tracer and Switch Port Assignment.
//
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
