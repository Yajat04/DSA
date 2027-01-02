class Solution {
public:
    int secondHighest(string s) {
        int maxi = INT_MIN;
        int secMax = INT_MIN;
        for(int i = 0; i < s.size(); i++){
            if(s[i] >= '0' && s[i] <= '9'){
                if(maxi < s[i] - '0'){
                    secMax = maxi;
                    maxi = s[i] - '0';
                }
                else if(maxi != s[i] - '0') secMax = max(secMax, s[i] - '0');
            }
        }

        if(secMax == INT_MIN) return -1;
        return secMax;
    }
};