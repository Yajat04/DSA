class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        int n = servers.size();
        int m = tasks.size();

        priority_queue <pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> free;
        for(int i = 0; i < n; i++) free.push({servers[i], i});
        priority_queue <tuple<long long,int,int>, vector<tuple<long long,int,int>>, 
                        greater<tuple<long long,int,int>>> busy;

        vector<int> ans(m);

        for(int i = 0; i < m; i++){
            while(!busy.empty()){
                auto [finito, wt, s] = busy.top();
                if(finito <= i){
                    busy.pop();
                    free.push({wt, s});
                }
                else break;
            }

            if(!free.empty()){
                auto [wt, s] = free.top();
                free.pop();

                ans[i] = s;
                busy.push({i + tasks[i], wt, s});
            }
            else{
                auto [finito, wt, s] = busy.top();
                busy.pop();

                ans[i] = s;
                busy.push({finito + tasks[i], wt, s});
            }
        }

        return ans;
    }
};