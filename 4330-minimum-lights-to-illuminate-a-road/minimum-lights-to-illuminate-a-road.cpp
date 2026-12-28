class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        stack <pair<int, int>> ranges;

        for(int i = 0; i < n; i++){
            if(lights[i] != 0){
                int low = max(0, i - lights[i]);
                int high = min(n-1, i + lights[i]);
                while(!ranges.empty()){
                    auto [l, h] = ranges.top();
                    if(low > h) break;
                    else {
                        low = min(low, l);
                        high = max(high, h);
                        ranges.pop();
                    }
                }
                ranges.push({low, high});
            }
        }

        int count = 0;
        int last = n-1;
        while(!ranges.empty()){
            auto [l, h] = ranges.top();
            ranges.pop();

            int diff = last - h;
            count += (diff + 2) / 3;
            last = l-1;
        }

        if(last >= 0) count += (last + 3) / 3;

        return count;
    }
};