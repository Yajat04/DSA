class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        set <int> st;
        for(int i = 0; i < bulbs.size(); i++){
            if(st.count(bulbs[i]) == 1) st.erase(bulbs[i]);
            else st.insert(bulbs[i]);
        }

        vector <int> ans(st.begin(), st.end());
        return ans;
    }
};