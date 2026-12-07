// Experiment 6:
// Write a program to simulate Go back N of Sliding Window Protocol in peer to peer mode and
// demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 6: Go-Back-N
// Lost frame -> receiver discards later frames -> resend from lost frame
// g++ 6.cpp -o 6.exe
#include <iostream>
using namespace std;

int main()
{
    int n, w, lost;
    cout << "Enter number of frames: ";
    cin >> n;
    cout << "Enter window size: ";
    cin >> w;
    cout << "Enter lost frame (-1 for none): ";
    cin >> lost;

    int base = 0;
    bool dropped = false;

    while (base < n)
    {
        int expected = base;

        for (int i = base; i < base + w && i < n; i++)
        {
            cout << "Sending Frame " << i;

            if (i == lost && !dropped)
            {
                cout << " -> LOST\n";
                dropped = true;
            }
            else if (i == expected)
            {
                cout << " -> ACK " << i << "\n";
                expected++;
            }
            else
                cout << " -> Discarded\n";
        }

        if (expected < base + w && expected < n)
            cout << "Timeout! Go back to Frame " << expected << "\n";

        base = expected;
    }

    cout << "All frames sent!\n";
    return 0;
}
