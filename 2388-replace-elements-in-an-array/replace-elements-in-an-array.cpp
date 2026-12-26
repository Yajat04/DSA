class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        map <int,int> mp;
        for(int i = 0; i < nums.size(); i++) mp[nums[i]] = i;
        
        for(int i = 0; i < operations.size(); i++){
            int u = operations[i][0];
            int v = operations[i][1];

            mp[v] = mp[u];
            mp.erase(u);
        }

        for (const auto& [key, val] : mp) {
        // use key and value
            nums[val] = key;
        }

        return nums;
    }
};