// Experiment 5:
// Write a program to simulate One Bit ARQ of Sliding Window Protocol in peer to peer mode and
// demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 5: One bit sliding window (Stop and Wait ARQ)
// g++ 5.cpp -o 5.exe
#include <iostream>
using namespace std;

int main()
{
    int n, lost;
    cout << "Enter number of frames: ";
    cin >> n;
    cout << "Enter lost frame (-1 for none): ";
    cin >> lost;

    bool dropped = false;
    int i = 0;

    while (i < n)
    {
        cout << "Sending Frame " << i << " (seq " << i % 2 << ")";

        if (i == lost && !dropped)
        {
            cout << " -> LOST. Timeout, resending\n";
            dropped = true;
            continue;          // send same frame again
        }

        cout << " -> ACK " << (i + 1) % 2 << " received\n";
        i++;                   // move to next frame
    }

    cout << "All frames sent!\n";
    return 0;
}
