class Solution {
    // connect height of pyramids with the number of pyramids it holds

    int cntPyr(vector<vector<int>> grid){
        int m = grid.size();
        int n = grid[0].size();
        int result = 0;

        // method as per inverted pyramids
        for(int i = 1; i < m; i++){ //the 0th row wont form any valid apex
            for(int j = 1; j < n-1; j++){
                if(grid[i][j] == 1 && grid[i-1][j] >= 1){
                    // use the smaller pyramids it comprise to form a possible/valid larger one 
                    grid[i][j] = min(grid[i-1][j-1], grid[i-1][j+1]) + 1;
                    result += grid[i][j] - 1;
                }
            }
        }

        return result;
    }
public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = 0;

        ans += cntPyr(grid);
        reverse(grid.begin(), grid.end());
        ans += cntPyr(grid);

        return ans;


    }
};