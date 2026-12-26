class Solution {
    // Since it is the problems like one el replace, one el leave etc one el constraint
    // We opt for prefix - suffix approach such that the prefix and suffix can be solved easily and used as the left and right of the single el in solving the problem
    // here dp gives tle therefore look towards greedy
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        // Invalid index here would be m, hence init all with m
        vector <int> firstFreeLeft(n, m); 
        int j = 0;
        for(int i = 0; i < n; i++){
            while(j < m && t[j] != s[i]) j++;
            if(j == m) break;
            firstFreeLeft[i] = ++j;
        }
        // Loop is: O(n + m) as for the next i the j starts from last position 
        // Also greedily we match 

        // Invalid index here would be -1, hence init all with -1
        vector <int> firstFreeRight(n, -1); 
        int k = m-1;
        for(int i = n-1; i >= 0; i--){
            while(k >= 0 && t[k] != s[i]) k--;
            if(k < 0) break;
            firstFreeRight[i] = --k;
        }

        for(int i = 0; i < n; i++){
            int leftFree = (i - 1 >= 0) ? firstFreeLeft[i-1] : 0; // The else(:) case is when there is no subseq on left of curr el in s
            int rightFree = (i + 1 <= n-1) ? firstFreeRight[i+1] : m-1; // The else(:) case is when there is no subseq on right of curr el in s

            if(leftFree <= rightFree) return true;
        }
        return false;
    }
};