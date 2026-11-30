class Solution {
    // dp: smells like unbounded knapsack problem, budget = bag size, take item any number of time
    // could only use dp and recursively call for take itslef and skip but that woul dbe unecessary
    //OR
    // 0/1 knapsack with,
    // greedy: but since it offers free copies for once only we gonna go through all i's then repetition will take place after it,
    // and on repeat one i count 1 copy therefore we take max of the cheapest one 
    
    /*
    The actual thought process to arrive at this
    This is the important part to develop for future problems.

    Whenever you encounter a problem involving repeated selections, ask:

    Question 1: Does selecting an element multiple times provide additional benefits?
    - If yes, we might need unbounded knapsack.
    - If no, we need to consider its benefit only once.
    Question 2: Are subsequent selections independent of the element selected?
    - If yes, we can potentially optimize them greedily.
    - If no, we may need additional DP states.
    Question 3: Can I prove that one choice dominates all other choices?

    Here, the cheapest item dominates every other item for subsequent purchases because all have identical marginal benefits (zero).
    */

    int findMaxItems(int i, int budget, vector<vector<int>>& items, vector <int> &freeCopies, vector<vector<int>> &dp, int cheapest){
        if(i < 0) return budget/cheapest; 
        // we assume the cheapest one is bought once before at this step as we dont add the free copies
        // the path in which it gets first time puchased on the exhaust of array will not be the optimal one hence will get ruled out of the answer
        if(dp[i][budget] != -1) return dp[i][budget];

        //take
        int take = 0;
        if(budget >= items[i][1]) take = 1 + freeCopies[i] + findMaxItems(i-1, budget - items[i][1], items, freeCopies, dp, cheapest);
        //skip
        int not_take = findMaxItems(i-1, budget, items, freeCopies, dp, cheapest);

        return dp[i][budget] = max(take, not_take);
    }
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        int cheapest = INT_MAX;
        vector <int> freeCopies(n, 0);
        for(int i = 0; i < n; i++){
            cheapest = min(cheapest, items[i][1]); 
            for(int j = 0; j < n; j++){
                if(i == j) continue;
                if(items[j][0] % items[i][0] == 0) freeCopies[i]++;
            }
        }

        vector<vector<int>> dp(n, vector<int> (budget+1, -1));
        return findMaxItems(n-1, budget, items, freeCopies, dp, cheapest);
    }
};