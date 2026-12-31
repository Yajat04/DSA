class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_map <int, int> freq;
        for(int i = 0; i < edges.size(); i++){
            freq[edges[i][0]]++;
            freq[edges[i][1]]++;
        }

        int n = freq.size();

        for(auto &[node, count]: freq){
            if(count == n-1) return node;
        }

        return -1;
    }
};