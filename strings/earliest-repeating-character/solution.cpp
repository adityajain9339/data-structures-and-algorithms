
// first-repeating-character
// earliest-repeating-character
// find-earliest-repeating-character
// mississippi

// Find the Earliest Repeating Character(this is the question !!)???..
// this is the problwm statement ....--------------->>>>>>>>>>>>>>
// Given a string S of length n, the task is to find the earliest repeated character in it.
//  The earliest repeated character means, the character that occurs more than once and whose second occurrence has the smallest index.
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


int main()
{
    string s = "\n\nmississippi";
    cout << firstRepChar(s);
    return 0;
}
// Time Complexity: O(n^2);
// Auxiliary Space: O(1);