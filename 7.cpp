// Experiment 7:
// Write a program to simulate Selective Repeat Modes of Sliding Window Protocol in peer to peer mode and
// demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 7: Selective Repeat
// Lost frame -> receiver buffers later frames -> resend ONLY lost frame
// g++ 7.cpp -o 7.exe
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

    bool ack[100] = {false};
    int base = 0;
    bool dropped = false;

    while (base < n)
    {
        int end = base + w;            // window is base .. end-1
        if (end > n) end = n;

        for (int i = base; i < end; i++)
        {
            if (ack[i]) continue;      // already received

            cout << "Sending Frame " << i;

            if (i == lost && !dropped)
            {
                cout << " -> LOST\n";
                dropped = true;
            }
            else
            {
                cout << " -> ACK " << i << "\n";
                ack[i] = true;
            }
        }

        while (base < n && ack[base]) base++;   // slide window

        if (base < end)                         // a frame in this window is missing
            cout << "Timeout! Resending only Frame " << base << "\n";
    }

    cout << "All frames sent!\n";
    return 0;
}
