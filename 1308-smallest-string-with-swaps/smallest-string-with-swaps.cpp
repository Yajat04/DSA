class Solution {
    // through transitivity one index could reach to the other 
    // using the indirect links the indices belonging to one group can swap in any of them indices
    // (In the group) smallest string that can be formed if there can be swap between any indices is the sorted order of literals available
    // groups can be made using dsu

    int findParent(int u, vector<int> &parent){
        if(parent[u] == u) return u;
        return parent[u] = findParent(parent[u], parent);
    }

    void dsu(int n, vector<int> &parent, vector<int> &rank, vector<vector<int>>& pairs){
        for(int i = 0; i < n; i++) parent[i] = i;

        for(int i = 0; i < pairs.size(); i++){
            int u = pairs[i][0];
            int v = pairs[i][1];
            
            int up = findParent(u, parent);
            int vp = findParent(v, parent);

            if(rank[up] == rank[vp]) {
                parent[vp] = up;
                rank[up]++;
            }
            else if(rank[up] > rank[vp]) parent[vp] = up;
            else parent[up] = vp;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        vector <int> parent (n, -1);
        vector <int> rank (n, 0);
        dsu(n, parent, rank, pairs);

        unordered_map <int, vector<int>> mp;
        for(int i = 0; i < n; i++){
            int root = findParent(i, parent);
            mp[root].push_back(i);
        }

        for(const auto& grp: mp){
            string temp = ""; 
            for(const auto& idx: grp.second){
                temp.push_back(s[idx]);
            }

            sort(temp.begin(), temp.end());
            for(int i = 0; i < grp.second.size(); i++){
                s[grp.second[i]] = temp[i];
            }
        }

        return s;
    }
};