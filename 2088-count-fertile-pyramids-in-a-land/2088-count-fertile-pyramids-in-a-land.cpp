class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int total = countNormalPyramids(grid);
        reverse(grid.begin(), grid.end());
        total += countNormalPyramids(grid);
        reverse(grid.begin(), grid.end()); // Restore original grid
        return total;
    }

private:
    int countNormalPyramids(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int count = 0;

        for (int i = m - 2; i >= 0; --i) {
            for (int j = 1; j + 1 < n; ++j) {
                if (dp[i][j] == 1) {
                    int maxHeight = min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]}) + 1;
                    dp[i][j] = maxHeight;
                    // Height 1 is just a single cell (not valid), so subtract 1
                    count += maxHeight - 1;
                }
            }
        }
        return count;
    }
};