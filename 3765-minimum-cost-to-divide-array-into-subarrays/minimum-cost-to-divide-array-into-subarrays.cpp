class Solution {
    long long minCost(int i, vector<int>& nums, vector<int>& cost, int k, vector <long long> &numSum,
                     vector <long long> &costSum, vector<long long> &dp){
        if(i == nums.size()) return 0;
        if(dp[i] != -1) return dp[i];

        long long mini = LLONG_MAX;
        for(int j = i; j < nums.size(); j++){
            long long currCost = 0;

            // for each possible s (s-wise)
            // currCost = (numSum[j] + k * subset) * (costSum[j] - (i > 0 ? costSum[i-1]: 0)+                     minCost(j+1, subset, nums, cost, k, numSum, costSum, dp);

            // dont consider/focus on s, rather try equalising the total cost till the end of the path, and focus just on i
            // Yes—exact intuition. You aren't keeping s accurate at each intermediate step; you're keeping the end-to-end partition total invariant.

            currCost = numSum[j] * (costSum[j] - (i > 0 ? costSum[i-1]: 0)) + 
                        k * (costSum[nums.size()-1] - (i > 0 ? costSum[i-1]: 0)) + 
                        minCost(j+1, nums, cost, k, numSum, costSum, dp);

            mini = min(mini, currCost);
        } 

        return dp[i] = mini;
    }
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector <long long> numSum(n+1, 0);
        vector <long long> costSum(n+1, 0);

        numSum[0] = nums[0];
        costSum[0] = cost[0];

        for(int i = 1; i < n; i++){
            numSum[i] = numSum[i-1] + nums[i]; 
            costSum[i] = costSum[i-1] + cost[i]; 
        }

        vector<long long> dp(n+1, -1);
        return minCost(0, nums, cost, k, numSum, costSum, dp);
    }
};