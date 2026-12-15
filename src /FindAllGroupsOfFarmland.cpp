class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = static_cast<int>(land.size());
        int n = static_cast<int>(land[0].size());
        vector<vector<int>> result;

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (land[r][c] == 1) {
                    int r1 = r;
                    int c1 = c;
                    int r2 = r;
                    int c2 = c;

                    while (c2 + 1 < n && land[r1][c2 + 1] == 1) {
                        ++c2;
                    }
                    while (r2 + 1 < m && land[r2 + 1][c1] == 1) {
                        ++r2;
                    }

                    for (int i = r1; i <= r2; ++i) {
                        for (int j = c1; j <= c2; ++j) {
                            land[i][j] = 0;
                        }
                    }

                    result.push_back({r1, c1, r2, c2});
                }
            }
        }

        return result;
    }
};
