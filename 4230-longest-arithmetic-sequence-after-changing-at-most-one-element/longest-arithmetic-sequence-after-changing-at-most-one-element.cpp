class Solution {
    // dp + recursion fails here as we are required to moe backwards as well as when the difference changes it leads to two options that is change current element or change the previous element

    // Use maths
    // min AP possible of len = 2 (always true), therefore we start checking from the 3rd element (i = 2)
    // if an AP found the len possible is AP_len + 1 as we can change 1 element (at most)
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        int len = 2;
        int ans = 2;
        // Part 1: find out individuals AP already existing and and finding out max len that could be made
        for(int i = 2; i < n; i++){
            if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2]) len++;
            else len = 2;

            ans = max(ans, min(len+1, n));//min of n and len+1 is because if all el forms AP then we cant do len+1
        }

        // Part 2: can we form a larger AP by merging two ap's on the changing element
        // hence check for all elements as merging el (or changing el) 
        // first and last el cant be merging el, they can only contribute to one way (already calculated above)
        for(int i = 1; i < n-1; i++){
            if(nums[i] - nums[i-1] == nums[i+1] - nums[i]) continue; //NO need to change as it is already calculated above as in single AP
            int d = nums[i+1] - nums[i-1];
            if(d%2 != 0) continue; //Cant form new AP by merging

            int left = 1;
            int j = i-1;
            while(j > 0 && nums[j] - nums[j-1] == d/2){
                left++;
                j--;
            }
            j = i+1;
            int right = 1;
            while(j < n-1 && nums[j+1] - nums[j] == d/2){
                right++;
                j++;
            }

            ans = max(ans, left + right + 1);
        }

        return ans;
        
    }
};