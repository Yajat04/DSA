class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Frequency of each factor that appears
        vector <int> freq(n + 1, 0);
        for(int i = 0; i < n; i++){
            freq[items[i][0]]++;
        }

        // FactorSum (num of factor it divides) for each factor
        vector <int> factorSum(n+1, 0);
        for(int f = 1; f <= n; f++){ 
        //Given that factor can be from 1 to n (hence took size of the vectors also as n+1)
            for(int j = f; j <= n; j += f){
            // looks for freq of f, 2f, 3f.....n (which can be largest factor present , like n = mf), factors will be of these kinds only as all the paramters are in int, and divides also means complete divide
                factorSum[f] += freq[j];
            }
        }

        // factorSum > 0 items
        vector <pair<int, int>> DoubleCount;
        int cheapest = INT_MAX;
        for(int i = 0; i < n; i++){
            if(factorSum[items[i][0]] > 1) DoubleCount.push_back({items[i][1], i});
            cheapest = min(cheapest, items[i][1]);
        }
        sort(DoubleCount.begin(), DoubleCount.end());

        // The greedy approach is to buy the cheap item first
        // even in double count one, what ever be the number of copies it can get, first we buy the cheap one or say we get two copies at a time at lower cost hence we first exhausts them and then move fwd 

        int ans = 0;

        int i = 0;
        while(budget > 0 && i < DoubleCount.size()){
            int price = DoubleCount[i].first;
            int item = DoubleCount[i].second;
            if(1LL * price >= 2 * 1LL* cheapest){
                ans += budget/cheapest;
                return ans;
            }
            else{
                int canBuy = budget/price;
                int wantBuy = factorSum[items[item][0]] - 1; // As it has to exclude itself
                ans += 2 * min(canBuy, wantBuy);
                budget -= price * min(canBuy, wantBuy);
                i++;
            }
        }

        if(budget > 0) return ans += budget/cheapest;
        return ans;
    }
};