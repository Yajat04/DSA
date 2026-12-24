class Solution { // through all substr (X) -> through individual chars (✓)
    // Appeal is unique characters in a string
    // we have to find for all possible substrings -> total appeal -> tle as O(n3)
    // using this brute force only we see the that the sum of the appeal of individual characters( that is to what substrings does th char x is contributing 1 in the appeal of that string) gives the total appeal
    // to find out the total substrings possible with "1" contribution via char x is same as the number of substrings it is uniquely part of 
    // (i+1) * (n-i) === num of start points * num of end points for the ith char
    // but here the char can repeat hence to avoid double counting, we will only count all possible subtrs for the first occurence and ignore the left part inclusive substrs for the next repeated occurences, since we want to count for the char to contribute only 1 in that substr
    // Ex: abbca
    // for i = 1 (b) use (i+1) * (n-i), which will include all substrs that carry this b ie this b contribute 1 to those substr, mind you that this gies total appeal of this b (doesnt contain for a, c etc)
    // same substr may be used in appeal of diff chars since appeal for that substr will be tot unique chars, but for the same char (repeated) must not use the same ssubstrings {b, bb, bbc, bbca, ab, abb, abbc, abbca}
    // but for i = 2 (b) it must not count those substrs which is already counted having prev b, hence for it 
    // the formula is (i - last[x]) * (n - i) , look the left part, {b, bc, bca}
    // therefore in total b contributes 1 to 11 substrings
    // similarly a does to 9 and c does to 8, in total = 28
    // hence for every new repetition the left part inclusive substr will be ignored while the right ones are still included


public:
    long long appealSum(string s) {
        vector <int> last(26, -1);
        int n = s.size();
        long long appeal = 0;
        for(int i = 0; i < n; i++){
            if(last[s[i] - 'a'] != -1) appeal += 1LL* (i - last[s[i] - 'a']) * 1LL*(n - i);
            else appeal += 1LL * (i + 1) * 1LL * (n - i);
            last[s[i] - 'a'] = i;
        }

        return appeal;
    }
};