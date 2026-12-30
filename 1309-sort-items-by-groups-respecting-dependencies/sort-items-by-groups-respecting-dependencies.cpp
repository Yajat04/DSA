class Solution {
    vector <int> topo(int n, unordered_map <int, vector<int>> &adj, vector <int> &inDeg){
        queue <int> q;
        vector <int> ans;

        for(int i = 0; i < n; i++){
            if(inDeg[i] == 0) q.push(i);
        }

        while(!q.empty()){
            int front = q.front();
            ans.push_back(front);
            q.pop();

            for(auto &nbr: adj[front]){
                inDeg[nbr]--;
                if(inDeg[nbr] == 0) q.push(nbr);
            }
        }

        if(ans.size() != n) return {};
        return ans;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int g = m;
        for(int i = 0; i < group.size(); i++){
            if(group[i] == -1){
                group[i] = g;
                g++;
            } 
        }

        unordered_map <int, vector<int>> adj;
        vector <int> inDeg(n, 0);

        unordered_map <int, vector<int>> adj_grp;
        vector <int> inDeg_grp(g, 0);

        for(int i = 0; i < beforeItems.size(); i++){
            for(int j =0; j < beforeItems[i].size(); j++){
                adj[beforeItems[i][j]].push_back(i);
                inDeg[i]++;

                if(group[i] != group[beforeItems[i][j]]){
                    adj_grp[group[beforeItems[i][j]]].push_back(group[i]);
                    inDeg_grp[group[i]]++;
                }
            }
        }

        vector <int> itemsOrder = topo(n, adj, inDeg);
        vector <int> grpsOrder = topo(g, adj_grp, inDeg_grp);

        if(itemsOrder.empty() || grpsOrder.empty()) return {};
        // either will be empty if there is not any valid of order forming as per dependencies

        vector<int> ans;
        
        vector<vector<int>> grps(g, vector<int>());
        for(int i = 0; i < itemsOrder.size(); i++){
            int grp = group[itemsOrder[i]];
            grps[grp].push_back(itemsOrder[i]);
        }

        for(int i = 0; i < grpsOrder.size(); i++){
            ans.insert(ans.end(), grps[grpsOrder[i]].begin(), grps[grpsOrder[i]].end());
        }

        return ans;
    }
};