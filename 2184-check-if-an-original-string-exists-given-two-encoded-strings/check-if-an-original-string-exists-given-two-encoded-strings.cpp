class Solution {
    // string s = "123";
    // int a = stoi(s);           // C++ string
    // int b = atoi(s.c_str());   // C-style string
    // Both store the integer 123.
    //One important distinction: stoi() can also report invalid input through exceptions, whereas atoi() returns 0 for invalid input.

    bool isAlpha(char ch){
        if(ch >= '0' && ch <= '9') return false;
        return true;
    }

    bool isDig(char ch){
        if(ch >= '0' && ch <= '9') return true;
        return false;
    }

    // gonna use pointer comparison between s1 and s2
    // The comparison would lead on basis of length formed for current iter for the two strs
    // len1 vs len2 (>, <, =) -> which can be done using single var as diff = len1 - len2 (>0, <0, =0)
    // if len1 is greater for the curr index then it means we require the characters from s2 to fill up these wildcards, vice versa
    // use recursion, dp to findout "all possible" combinations for the numbers like: 123 -> 1, 12, 123 

    bool doesExist(int i1, int i2, int diff, string &s1, string &s2, vector<vector<vector<int>>> &dp){
        if(i1 >= s1.size() && i2 >= s2.size()){
            if(diff == 0) return true;
            return false;
        }

        if(dp[i1][i2][diff + 999] != -1) return dp[i1][i2][diff + 999];
        
        // when the curr in s1 is a digit, then we have to check for all its combo like: 123 -> 1, 12, 123 
        if(i1 < s1.size() && isDig(s1[i1])){
            int num = 0;
            for(int j = i1; j < s1.size() && j < i1 + 3 && isDig(s1[j]); j++){
                num = num*10 + (s1[j] - '0');
                if(doesExist(j+1, i2, diff + num, s1, s2, dp)) return dp[i1][i2][diff + 999] = true; //i2 remain as it is, will be handled on next iter
                //else return nothing
            }
        }
 
        // do not put else since it has to check for cross combos with s2 for the curr comb of dig in s1(if it is) otherwise works for the char in s1 also 
        if(i2 < s2.size() && isDig(s2[i2])){
            int num = 0;
            for(int j = i2; j < s2.size() && j < i2 + 3 && isDig(s2[j]); j++){
                num = num*10 + (s2[j] - '0');
                if(doesExist(i1, j+1, diff - num, s1, s2, dp)) return dp[i1][i2][diff + 999] = true;
                //else return nothing
            }
        }

        // The above two ifs handles cases: both nums, either nums
        // Now for the chars: either of both

        // if diff -> pos then we have to ask to s2 to fill the blank spaces with wildcards
        if(diff > 0 && i2 < s2.size() && isAlpha(s2[i2])){
            if(doesExist(i1, i2+1, diff - 1, s1, s2, dp)) return dp[i1][i2][diff + 999] = true;
        }

        // if diff -> neg then we have to ask to s1 to fill the blank spaces with wildcards
        else if(diff < 0 && i1 < s1.size() && isAlpha(s1[i1])){
            if(doesExist(i1+1, i2, diff + 1, s1, s2, dp)) return dp[i1][i2][diff + 999] = true;
        }

        // if balanced till now then the next char must match
        else if(diff == 0 && i1 < s1.size() && i2 < s2.size() && s1[i1] == s2[i2]){
            if(doesExist(i1+1, i2+1, diff, s1, s2, dp)) return dp[i1][i2][diff + 999] = true;
        }
        
        return dp[i1][i2][diff + 999] = false;
    }
    
public:
    bool possiblyEquals(string s1, string s2) {
        int n1 = s1.size();
        int n2 = s2.size();
        //max diff = 999, min diff = -999 for 3 dig numbers (max allowed as per constraints)
        int allDiff = 999 * 2;
        // As -999 as 0 and 999 as 1998, offset = 999, to make valid dp indices

        // For safety use n1 + 1 and n2 + 1 as either i1 annd i2 may reach n1 and n2 in case when the other isnt fuly explored
        vector<vector<vector<int>>> dp(n1 + 1, vector<vector<int>> (n2 + 1, vector<int> (allDiff + 1, -1)));
        return doesExist(0, 0, 0, s1, s2, dp);
    }
};