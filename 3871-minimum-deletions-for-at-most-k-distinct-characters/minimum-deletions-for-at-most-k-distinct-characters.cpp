class Solution {
public:
    int minDeletion(string s, int k) {
        int n = s.size();

        int count = 0;
        vector <int> freq(26, 0);
        for(int i = 0; i < s.size(); i++){
            if(freq[s[i] - 'a'] == 0) count++;
            freq[s[i] - 'a']++;
        }

        int ans = 0;
        sort(freq.begin(), freq.end());
        for(int i = 0; i < 26; i++){
            if(count <= k) return ans;
            if(freq[i] != 0){
                ans += freq[i];
                count--;
            }
        }

        return 0;
    }
};