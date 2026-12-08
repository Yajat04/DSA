class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long mini = LLONG_MAX;
        int n = nums.size();
        long long totSum = 0;
        for(auto &it: nums){
            totSum += it;
        }

        long long leftSum = 0;
        long long rightSum = totSum;

        int min_idx = -1;
        for(int i = 0; i < n; i++){
            leftSum += nums[i];
            rightSum -= nums[i];
            long long absDiff;
            if(n-i-1 > 0) absDiff = abs((leftSum / (1LL * (i+1))) - (rightSum / (1LL * (n - i - 1))));
            else absDiff = leftSum / (1LL * (i+1));
            if(absDiff < mini){
                mini = absDiff;
                min_idx = i;
            }
        }

        return min_idx;
    }
};