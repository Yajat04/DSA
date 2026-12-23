class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        queue <pair<int, int>> q;
        vector<vector<int>> vis(m, vector<int>(n, 0));
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};
        vector<vector<int>> ans;
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                if(land[i][j] == 1 && vis[i][j] != 1){
                    pair <int, int> top_left = {i, j};
                    pair <int, int> bottom_right = {i, j};
                    q.push({i, j});
                    while(!q.empty()){
                        auto [r, c] = q.front();
                        if(r < top_left.first || c < top_left.second){
                            top_left.first = r;
                            top_left.second = c;
                        }

                        if(r > bottom_right.first || c > bottom_right.second){
                            bottom_right.first = r;
                            bottom_right.second = c;
                        }

                        q.pop();
                        for(int k = 0; k < 4; k++){
                            int nr = r + dx[k];
                            int nc = c + dy[k];

                            if(nr >= 0 && nr < m && nc >= 0 && nc < n && land[nr][nc] == 1 && vis[nr][nc] == 0){
                                vis[nr][nc] = 1;
                                q.push({nr, nc});
                            }
                        }
                    }

                    ans.push_back({top_left.first, top_left.second, bottom_right.first, bottom_right.second});
                }
            }
        }

        return ans;
    }
};