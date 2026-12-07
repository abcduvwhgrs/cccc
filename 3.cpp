// Experiment 3:
// Write a program for error detection and correction for 7/8 bits ASCII codes using Hamming Codes or CRC.
// Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 3: Hamming code for 7-bit ASCII (11-bit code)
// Parity at positions 1,2,4,8. Data at 3,5,6,7,9,10,11
// g++ 3.cpp -o 3.exe
#include <iostream>
#include <string>
using namespace std;

int main()
{
    char ch;
    cout << "Enter a character: ";
    cin >> ch;

    int h[12] = {0};
    int pos[7] = {3, 5, 6, 7, 9, 10, 11};

    // Put 7 ASCII bits into data positions
    for (int i = 0; i < 7; i++)
        h[pos[i]] = (ch >> (6 - i)) & 1;

    // Parity bit p = XOR of all positions that have bit p set
    for (int p = 1; p <= 8; p *= 2)
        for (int i = 1; i <= 11; i++)
            if ((i & p) && i != p)
                h[p] ^= h[i];

    cout << "Hamming Code: ";
    for (int i = 1; i <= 11; i++) cout << h[i];

    // Make an error
    int e;
    cout << "\nEnter bit position to flip (0 = no error): ";
    cin >> e;
    if (e >= 1 && e <= 11) h[e] ^= 1;

    cout << "Received:     ";
    for (int i = 1; i <= 11; i++) cout << h[i];

    // Receiver: find error position
    int errorPos = 0;
    for (int p = 1; p <= 8; p *= 2)
    {
        int x = 0;
        for (int i = 1; i <= 11; i++)
            if (i & p) x ^= h[i];
        if (x) errorPos += p;
    }

    if (errorPos == 0)
        cout << "\nNo error\n";
    else
    {
        cout << "\nError at position " << errorPos << "\n";
        h[errorPos] ^= 1;
    }

    // Get character back
    int value = 0;
    for (int i = 0; i < 7; i++)
        value = value * 2 + h[pos[i]];
    cout << "Corrected character: " << char(value) << "\n";

    return 0;
}
