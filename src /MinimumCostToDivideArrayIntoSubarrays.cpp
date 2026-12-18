class Solution {
private:
    struct Line {
        long long m;
        long long c;

        long long eval(long long x) const {
            return m * x + c;
        }
    };

    static bool isRedundant(const Line& l1, const Line& l2, const Line& l3) {
        // Prune l2 if intersection(l1, l3) <= intersection(l1, l2) for min-hull with decreasing slopes.
        __int128 lhs = static_cast<__int128>(l3.c - l1.c) * (l1.m - l2.m);
        __int128 rhs = static_cast<__int128>(l2.c - l1.c) * (l1.m - l3.m);
        return lhs <= rhs;
    }

public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNum(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long totalCost = prefCost[n];
        vector<long long> dp(n + 1, 0);
        deque<Line> hull;

        for (int l = n - 1; l >= 0; --l) {
            Line curLine{
                prefNum[l + 1],
                prefNum[l + 1] * prefCost[l + 1] + dp[l + 1]
            };

            while (hull.size() >= 2 && isRedundant(hull[hull.size() - 2], hull.back(), curLine)) {
                hull.pop_back();
            }
            hull.push_back(curLine);

            const long long x = -prefCost[l];
            while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x)) {
                hull.pop_front();
            }

            const long long shiftPenalty = static_cast<long long>(k) * (totalCost - prefCost[l]);
            dp[l] = hull.front().eval(x) + shiftPenalty;
        }

        return dp[0];
    }
};
