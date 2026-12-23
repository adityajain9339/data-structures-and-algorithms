Approach 1: Contribution Method
Intuition
The appeal of a string is the number of distinct characters in it. The most direct approach enumerates every substring and counts its distinct characters, taking O(n 
2
 ) time. This is too slow when n can be up to 10 
5
 , so we need to optimize it.

Instead of enumerating substrings, we can count the contribution of each position. The sum of all character contributions is the answer.

For the character s 
i
​
  at position i, we count how many substrings receive a contribution of 1 from it. To avoid counting the same character more than once in a substring, we attribute each distinct character's contribution to its first occurrence in that substring. Thus, s 
i
​
  contributes to a substring if and only if:

The substring contains position i.
The character s 
i
​
  does not appear in the substring before position i.
Let last[s 
i
​
 ] be the most recent index before i where s 
i
​
  appeared, or −1 if it has not appeared before. For example, take s = "abbca" (n=5):

i	s 
i
​
 	last[s 
i
​
 ]	Possible left endpoints	Possible right endpoints	Substrings receiving a contribution
0	'a'	−1	0	[0,4]	"a", "ab", "abb", "abbc", "abbca"
1	'b'	−1	[0,1]	[1,4]	"b", "bb", "bbc", "bbca", "ab", "abb", "abbc", "abbca"
2	'b'	1	2	[2,4]	"b", "bc", "bca"
3	'c'	−1	[0,3]	[3,4]	"c", "ca", "bc", "bca", "bbc", "bbca", "abbc", "abbca"
4	'a'	0	[1,4]	4	"a", "ba", "bba", "abba"
For s 
i
​
  to contribute, the left endpoint can be any position from last[s 
i
​
 ]+1 to i (inclusive), so that s 
i
​
  does not occur earlier in the substring. The right endpoint can be any position from i to n−1 (inclusive), so that the substring contains position i. Therefore, the number of substrings to which s 
i
​
  contributes is

(i−last[s 
i
​
 ])⋅(n−i).

Summing the contributions of all positions gives the answer:

ans=∑ 
i=0
n−1
​
 (i−last[s 
i
​
 ])⋅(n−i).

Implementation


class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        int n = s.size();
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            ans += 1LL * (i - last[c]) * (n - i);
            last[c] = i;
        }
        return ans;
    }
};
Complexity Analysis
Let n be the length of s, and let ∣Σ∣=26 be the size of the character set.

Time complexity: O(n).

We traverse the string once.

Space complexity: O(∣Σ∣).

The array last stores the previous index of each character.

Approach 2: Incremental Method
Intuition
Group all substrings by the index of their final character. If we compute the sum of the appeals of all substrings in each group and add these sums, we obtain the sum of the appeals of all substrings, which is the answer.

The key is the relation between adjacent groups: every substring ending at position i is either the single-character substring s 
i
​
  itself or obtained by appending s 
i
​
  to a substring ending at position i−1 (when i>0). As we traverse s from left to right, we only need to determine how much the sum of appeals in group i increases compared to group i−1:

If s 
i
​
  has not appeared before, there are i substrings ending at position i−1 (their left endpoints range from 0 to i−1). Appending s 
i
​
  increases the appeal of each by 1, adding i in total. The single-character substring at position i contributes another 1, so the total increase is i+1.
If s 
i
​
  appeared before, let j be its most recent index before i. Substrings whose left endpoint is in [0,j] already contain s 
i
​
 , so appending it does not change their appeal. The i−j−1 substrings whose left endpoint is in [j+1,i−1] do not contain s 
i
​
 , so each gains 1. Adding the single-character substring at position i gives a total increase of i−j.
If we represent a character that has not appeared before by last[s 
i
​
 ]=−1, both cases are unified: the sum of appeals in group i increases by i−last[s 
i
​
 ] compared to group i−1.

We can simulate this process. During the traversal, we use sum to maintain the sum of the appeals of all substrings ending at the current position, and we use the array last to store each character's most recent index (or −1 if it has not appeared). At each position i, we increase sum by i−last[s 
i
​
 ], update last[s 
i
​
 ]=i, and add the current sum to the answer. For s = "abbca", sum successively takes the values 1,3,4,8,12, whose sum is 28.

Implementation


class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        long long ans = 0;
        int sum = 0;
        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            sum += i - last[c];
            ans += sum;
            last[c] = i;
        }

        return ans;
    }
};
Complexity Analysis
Let n be the length of s, and let ∣Σ∣=26 be the size of the character set.

Time complexity: O(n).

We traverse the string once.

Space complexity: O(∣Σ∣).

The array last stores the previous index of each character.

 
Next
Contribution Technique | Last Occurrence | Three Working Ways