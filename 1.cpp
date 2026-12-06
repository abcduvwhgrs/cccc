// Exp 1: Line coding with graph
// g++ 1.cpp -o 1.exe
#include <iostream>
#include <string>
using namespace std;

string data;

// v has 2 values per bit (first half, second half): 1 = +V, 0 = 0, -1 = -V
void graph(string name, int v[])
{
    cout << "\n" << name << "\n";
    cout << "     ";
    for (char b : data) cout << " " << b << "  ";
    cout << "\n";

    int levels[3] = {1, 0, -1};
    string label[3] = {" +V |", "  0 |", " -V |"};

    for (int r = 0; r < 3; r++)
    {
        cout << label[r];
        for (int i = 0; i < 2 * data.length(); i++)
        {
            if (v[i] == levels[r]) cout << "__";
            else cout << "  ";
        }
        cout << "\n";
    }
}

int main()
{
    cout << "Enter Binary Data: ";
    cin >> data;
    int n = data.length();
    int v[200];

    // Unipolar NRZ: 1 -> +V, 0 -> 0
    for (int i = 0; i < n; i++)
        v[2*i] = v[2*i+1] = (data[i] == '1') ? 1 : 0;
    graph("Unipolar NRZ", v);

    // Polar NRZ: 1 -> +V, 0 -> -V
    for (int i = 0; i < n; i++)
        v[2*i] = v[2*i+1] = (data[i] == '1') ? 1 : -1;
    graph("Polar NRZ", v);

    // NRZ-I: 1 -> invert level, 0 -> same level
    int level = -1;
    for (int i = 0; i < n; i++)
    {
        if (data[i] == '1') level = -level;
        v[2*i] = v[2*i+1] = level;
    }
    graph("NRZ Inverted", v);

    // Bipolar AMI: 0 -> 0, 1 -> +V and -V alternately
    level = 1;
    for (int i = 0; i < n; i++)
    {
        if (data[i] == '1') { v[2*i] = v[2*i+1] = level; level = -level; }
        else v[2*i] = v[2*i+1] = 0;
    }
    graph("Bipolar AMI", v);

    // Manchester: 1 -> low to high, 0 -> high to low
    for (int i = 0; i < n; i++)
    {
        if (data[i] == '1') { v[2*i] = -1; v[2*i+1] = 1; }
        else                { v[2*i] = 1;  v[2*i+1] = -1; }
    }
    graph("Manchester", v);

    // Differential Manchester: always change in middle,
    // 0 -> change at start, 1 -> no change at start
    level = 1;
    for (int i = 0; i < n; i++)
    {
        if (data[i] == '0') level = -level;
        v[2*i] = level;
        level = -level;
        v[2*i+1] = level;
    }
    graph("Differential Manchester", v);

    return 0;
}
