class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<unsigned int> prereqMask(n, 0U);
        for (const auto& e : edges) {
            int u = e[0];
            int v = e[1];
            prereqMask[v] |= (1U << u);
        }

        const unsigned int fullMask = (1U << n) - 1U;
        const int NEG_INF = INT_MIN / 4;
        vector<int> dp(1U << n, NEG_INF);
        dp[0] = 0;

        for (unsigned int mask = 0; mask < fullMask; ++mask) {
            if (dp[mask] == NEG_INF) {
                continue;
            }
            int pos = __builtin_popcount(mask) + 1;
            int baseProfit = dp[mask];

            for (int v = 0; v < n; ++v) {
                unsigned int bit = 1U << v;
                if ((mask & bit) == 0U && (mask & prereqMask[v]) == prereqMask[v]) {
                    unsigned int nextMask = mask | bit;
                    int candidate = baseProfit + score[v] * pos;
                    if (candidate > dp[nextMask]) {
                        dp[nextMask] = candidate;
                    }
                }
            }
        }

        return dp[fullMask];
    }
};
