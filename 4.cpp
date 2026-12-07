// Experiment 4:
// Write a program for error detection and correction using CRC.
// Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.
//
// Exp 4: CRC error detection
// g++ 4.cpp -o 4.exe
// Try: data 100100, key 1101 -> CRC 001
#include <iostream>
#include <string>
using namespace std;

// Modulo-2 division, returns remainder
string divide(string data, string key)
{
    for (int i = 0; i + key.length() <= data.length(); i++)
        if (data[i] == '1')
            for (int j = 0; j < key.length(); j++)
                data[i + j] = (data[i + j] == key[j]) ? '0' : '1';

    return data.substr(data.length() - key.length() + 1);
}

int main()
{
    string data, key;
    cout << "Enter data: ";
    cin >> data;
    cout << "Enter key: ";
    cin >> key;

    // Sender
    string appended = data + string(key.length() - 1, '0');
    string crc = divide(appended, key);
    string codeword = data + crc;
    cout << "CRC: " << crc << "\n";
    cout << "Codeword: " << codeword << "\n";

    // Receiver
    string received;
    cout << "\nEnter received codeword: ";
    cin >> received;

    string rem = divide(received, key);
    cout << "Remainder: " << rem << "\n";

    if (rem.find('1') != string::npos)
        cout << "Error detected\n";
    else
        cout << "No error\n";

    return 0;
}
