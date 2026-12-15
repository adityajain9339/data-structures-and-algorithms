
// first-repeating-character
// earliest-repeating-character
// find-earliest-repeating-character
// mississippi
#include <bits/stdc++.h>
using namespace std;

string firstRepChar(string& s)
{
    // Get the size of the input string
    int n = s.size();

    // Iterate through each character in the string
    for (int i = 0; i < n; i++) {


        for (int j = 0; j < i; j++) {
            if (s[i] == s[j]) {


                string result = "";
                result += s[i];
                return result;
            }
        }
    }

    // If no repeating character is found, return "-1"
    return "-1";
}

// Driver code
int main()
{
    string s = "\n\nmississippi";
    cout << firstRepChar(s);
    return 0;
}