#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:

    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);
        int ans = 0;
        for (auto x : s)
            freq[x - 'a']++;
        int cnt = 0;
        for (auto ch : freq)
            if (ch != 0)
                cnt++;

        sort(freq.begin(), freq.end());
        int req = cnt - k;
        for (auto x : freq) {
            if (x != 0 && req > 0) {
                ans += x;
                req--;
            }
        }
        return ans;
    }
};
struct TestCase {
    std::string s;
    int k;
    int expected;
    std::string description;
};

int main() {
    Solution solution;
    
    // Define a comprehensive suite of test cases
    std::vector<TestCase> tests = {
        {"aabbcc", 2, 2, "Standard case: reduce 3 distinct chars to 2"},
        {"aabbcc", 3, 0, "k equals the number of distinct characters"},
        {"aabbcc", 1, 4, "Reduce 3 distinct chars to 1"},
        {"abcde",  2, 3, "All characters have a frequency of 1"},
        {"",       0, 0, "Edge case: Empty string"},
        {"aaaa",   1, 0, "Edge case: Only 1 distinct character, k=1"},
        {"aabbcc", 0, 6, "Edge case: k=0, must delete everything"}
    };

    int passed = 0;
    
    std::cout << "Running tests for minDeletion...\n";
    std::cout << "-----------------------------------\n";

    // Execute and validate each test case
    for (size_t i = 0; i < tests.size(); ++i) {
        const TestCase& tc = tests[i];
        int result = solution.minDeletion(tc.s, tc.k);
        
        if (result == tc.expected) {
            std::cout << "[PASS] Test " << i + 1 << ": " << tc.description << "\n";
            passed++;
        } else {
            std::cout << "[FAIL] Test " << i + 1 << ": " << tc.description << "\n";
            std::cout << "       Input: s=\"" << tc.s << "\", k=" << tc.k << "\n";
            std::cout << "       Expected: " << tc.expected << " | Got: " << result << "\n";
        }
    }

    std::cout << "-----------------------------------\n";
    std::cout << "Results: " << passed << "/" << tests.size() << " tests passed.\n";

    // Return 0 if all tests passed, 1 if any failed (Crucial for CI/CD pipelines)
    return (passed == tests.size()) ? 0 : 1; 
}