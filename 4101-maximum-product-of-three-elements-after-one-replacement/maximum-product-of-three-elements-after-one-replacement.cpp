class Solution {    
public:
    long long maxProduct(vector<int>& nums) {
        //one min Prod of two
        //one max prod of two

        int max1 = INT_MIN;
        int max2 = INT_MIN;
        int min1 = INT_MAX;
        int min2 = INT_MAX;

        for(int i = 0; i < nums.size(); i++){
            if(max1 >= nums[i]) max2 = max(max2, nums[i]);
            else{
                max2 = max1;
                max1 = max(max1, nums[i]);
            }

            if(min1 <= nums[i]) min2 = min(min2, nums[i]);
            else {
                min2 = min1;
                min1 = min(min1, nums[i]);
            }
        }

        long long minsProd = (long long)min1 * (long long)min2;
        long long maxsProd = (long long)max1 * (long long)max2;

        long long maxProd = max(minsProd, maxsProd);

        long long crossProd = (long long)min1 * (long long)max1;
        long long minProd = min(minsProd, crossProd);

        long long third = 100000LL;
        if(minProd < 0 && maxProd >= 0) return max((-third)*minProd, (third)*maxProd);
        if(maxProd < 0) return (-third)*minProd;
        return (third)*maxProd;
    }
};