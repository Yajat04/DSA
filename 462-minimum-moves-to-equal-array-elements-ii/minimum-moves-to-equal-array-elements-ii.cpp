class Solution {
    // That's the fundamental reason your sum approach fails: opposite-direction movements cancel mathematically, but they cannot cancel in the actual move count.
    // Sum approach gives the correct answer, What matters is that all differences relative to the target have the same sign. (doesnt matter if all numbers are pos or all neg or mix)
    // hence here it fails as the target isnt fixed 

    // Hence use median approach as, greedily thats the target to get min moves since numbers are neg and pos and mainly "both inc and dec is allowed"

    int findMoves(int med, vector<int>& nums){
        int ans = 0;
        for(auto num : nums){
            ans += abs(num - med);
        }

        return ans;
    }
public:
    int minMoves2(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end());

        if(n%2 == 0) return min(findMoves(nums[n/2], nums), findMoves(nums[n/2-1], nums));
        return findMoves(nums[n/2], nums);
    }
};