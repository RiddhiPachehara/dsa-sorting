class Solution {
private:
    long long countPyramids(const vector<vector<int>>& grid, bool upward) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        vector<vector<int>> dp(m, vector<int>(n, 0));
        long long total = 0;

        int startRow = upward ? m - 1 : 0;
        int endRow = upward ? -1 : m;
        int step = upward ? -1 : 1;

        for (int r = startRow; r != endRow; r += step) {
            int adjRow = upward ? r + 1 : r - 1;
            bool hasAdjRow = upward ? (adjRow < m) : (adjRow >= 0);

            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    dp[r][c] = 0;
                    continue;
                }

                if (!hasAdjRow) {
                    dp[r][c] = 1;
                } else {
                    int left = (c > 0) ? dp[adjRow][c - 1] : 0;
                    int mid = dp[adjRow][c];
                    int right = (c + 1 < n) ? dp[adjRow][c + 1] : 0;
                    dp[r][c] = 1 + min({left, mid, right});
                }

                if (dp[r][c] > 1) {
                    total += static_cast<long long>(dp[r][c] - 1);
                }
            }
        }

        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        long long upright = countPyramids(grid, true);
        long long inverse = countPyramids(grid, false);
        return static_cast<int>(upright + inverse);
    }
};
