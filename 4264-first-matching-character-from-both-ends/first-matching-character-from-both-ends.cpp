class Solution {
public:
    int firstMatchingIndex(string s) {
        int left = 0;
        int right = s.size() - 1;

        while(left <= right - left){
            if(s[left] == s[right-left]) return left;
            left++;
        } 

        return -1;
    }
};