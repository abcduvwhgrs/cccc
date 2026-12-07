// Experiment 15:
// Implement Subnetting and Test IP Addressing Schemes using a packet tracer tool.
//
// Exp 15: Subnetting (use output in Packet Tracer, see 15_packet_tracer.txt)
// g++ 15.cpp -o 15.exe
// Try: 192 168 1 0, prefix 24, subnets 4
#include <iostream>
using namespace std;

void printIP(unsigned int ip)
{
    cout << (ip >> 24) << "." << ((ip >> 16) & 255) << "."
         << ((ip >> 8) & 255) << "." << (ip & 255);
}

int main()
{
    int a, b, c, d, prefix, subnets;
    cout << "Enter network IP as 4 numbers (example 192 168 1 0): ";
    cin >> a >> b >> c >> d;
    cout << "Enter prefix (example 24): ";
    cin >> prefix;
    cout << "Enter number of subnets: ";
    cin >> subnets;

    unsigned int ip = (a << 24) | (b << 16) | (c << 8) | d;

    // bits to borrow
    int bits = 0;
    while ((1 << bits) < subnets) bits++;

    int newPrefix = prefix + bits;
    unsigned int block = 1u << (32 - newPrefix);     // addresses per subnet
    unsigned int mask = 0xFFFFFFFFu << (32 - newPrefix);

    cout << "\nNew subnet mask: ";
    printIP(mask);
    cout << " (/" << newPrefix << ")\n";
    cout << "Hosts per subnet: " << block - 2 << "\n\n";

    for (int i = 0; i < (1 << bits); i++)
    {
        unsigned int net = ip + i * block;
        cout << "Subnet " << i + 1 << ": Network ";
        printIP(net);
        cout << "  Hosts ";
        printIP(net + 1);
        cout << " - ";
        printIP(net + block - 2);
        cout << "  Broadcast ";
        printIP(net + block - 1);
        cout << "\n";
    }
    return 0;
}
