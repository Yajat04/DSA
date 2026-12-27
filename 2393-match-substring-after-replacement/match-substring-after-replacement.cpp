class Solution {
    bool doesExist(int i, int j, string &s, string &sub, unordered_map<char, set<char>> &mp) {
        if ((int)sub.size() - i > (int)s.size() - j) return false;
        while (i < (int)sub.size() && j < (int)s.size()) {
            if (s[j] != sub[i]) {
                if (mp.find(sub[i]) == mp.end() || mp[sub[i]].find(s[j]) == mp[sub[i]].end()) {
                    return false;
                }
            }
            i++;
            j++;
        }

        return i == (int)sub.size();
    }

public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int m = sub.size();
        int n = s.size();
        if (m == 0) return true;
        if (m > n) return false;

        unordered_map<char, set<char>> mp;
        for (int i = 0; i < (int)mappings.size(); i++) {
            mp[mappings[i][0]].insert(mappings[i][1]);
        }

        for (int j = 0; j <= n - m; j++) {
            if (s[j] == sub[0] || (mp.find(sub[0]) != mp.end() && mp[sub[0]].find(s[j]) != mp[sub[0]].end())) {
                if (doesExist(1, j + 1, s, sub, mp)) return true;
            }
        }

        return false;
    }
};