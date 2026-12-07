// Experiment 1:
// Write a program in C++/JAVA to implement -
// a. Unipolar NRZ, Polar
// b. NRZ, NRZ Inverted, Bipolar Encoding
// c. Manchester Encoding and Differential Manchester Encoding.
//

#include <iostream>
#include <string>
using namespace std;

string bits;

void graph(string name, int v[])
{
    cout << "\n" << name << "\n";
    cout << "     ";

    for (char b : bits)
        cout << " " << b << "  ";

    cout << "\n";

    int levels[3] = {1, 0, -1};
    string label[3] = {" +V |", "  0 |", " -V |"};

    for (int r = 0; r < 3; r++)
    {
        cout << label[r];

        for (int i = 0; i < 2 * bits.length(); i++)
        {
            if (v[i] == levels[r])
                cout << "__";
            else
                cout << "  ";
        }
        cout << "\n";
    }
}

int main()
{
    cout << "Enter Binary Data: ";
    cin >> bits;

    int n = bits.length();
    int v[200];

    // Unipolar NRZ
    for (int i = 0; i < n; i++)
        v[2*i] = v[2*i+1] = (bits[i] == '1') ? 1 : 0;
    graph("Unipolar NRZ", v);

    // Polar NRZ
    for (int i = 0; i < n; i++)
        v[2*i] = v[2*i+1] = (bits[i] == '1') ? 1 : -1;
    graph("Polar NRZ", v);

    // NRZ-I
    int level = -1;
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == '1')
            level = -level;

        v[2*i] = v[2*i+1] = level;
    }
    graph("NRZ Inverted", v);

    // Bipolar AMI
    level = 1;
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == '1')
        {
            v[2*i] = v[2*i+1] = level;
            level = -level;
        }
        else
            v[2*i] = v[2*i+1] = 0;
    }
    graph("Bipolar AMI", v);

    // Manchester
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == '1')
        {
            v[2*i] = -1;
            v[2*i+1] = 1;
        }
        else
        {
            v[2*i] = 1;
            v[2*i+1] = -1;
        }
    }
    graph("Manchester", v);

    // Differential Manchester
    level = 1;
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == '0')
            level = -level;

        v[2*i] = level;
        level = -level;
        v[2*i+1] = level;
    }
    graph("Differential Manchester", v);

    return 0;
}
