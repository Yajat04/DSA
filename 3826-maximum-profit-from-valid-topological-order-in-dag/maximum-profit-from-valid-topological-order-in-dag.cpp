class Solution {
    // Kahn's algorithm doesn't require a vis array. ( queue + inDeg), queue handles the vis discripency
    // However, the DP approach require a separate vis track. (vis + inDeg) but we use bitmask dp to make it easier to handle vis track (not use vis array)
    int maxSolve(int mask, int n, vector <int> &inDeg, unordered_map <int, vector<int>> &adj, 
                    vector<int>& score, vector <int> &dp){
        if(mask == (1 << n) - 1) return 0;
        if(dp[mask] != -1) return dp[mask];

        int position = __builtin_popcount(mask) + 1;
        int maxi = INT_MIN; // since there can be multiple non vis with inDeg = 0; therefore they build diff valid toposorts hence all need to be accounted, and hence max of their(paths) profit need to be stored
        // here the next visit is done on the overall scale and not just restricted to any one node
        for(int i = 0; i < n; i++){
            if(!(mask & (1 << i)) && inDeg[i] == 0){
                for(auto &nbr: adj[i]) inDeg[nbr]--; 

                int profit = position * score[i] + maxSolve(mask | (1 << i), n, inDeg, adj, score, dp);
                maxi = max(maxi, profit);

                for(auto &nbr: adj[i]) inDeg[nbr]++; 
                //undo change for the curr path (refresh for next possible candidate)
            }  
        }

        return dp[mask] = maxi;
    }
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        unordered_map <int, vector<int>> adj;
        vector <int> inDeg(n, 0);
        for(int i = 0; i < edges.size(); i++){
            adj[edges[i][0]].push_back(edges[i][1]);
            inDeg[edges[i][1]]++;
        }

        vector <int> dp((1 << n) - 1, -1);
        return maxSolve(0, n, inDeg, adj, score, dp);
    }
};