class Solution {
public:
    int minLights(vector<int>& lights) {
        const int n = static_cast<int>(lights.size());

        vector<pair<int, int>> intervals;
        intervals.reserve(n);
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                intervals.emplace_back(l, r);
            }
        }

        sort(intervals.begin(), intervals.end());

        int coveredUpTo = 0;
        int ptr = 0;
        int bestExistingRight = -1;
        int added = 0;
        const int m = static_cast<int>(intervals.size());

        while (coveredUpTo < n) {
            while (ptr < m && intervals[ptr].first <= coveredUpTo) {
                bestExistingRight = max(bestExistingRight, intervals[ptr].second);
                ++ptr;
            }

            if (bestExistingRight >= coveredUpTo) {
                coveredUpTo = bestExistingRight + 1;
            } else {
                int pos = min(n - 1, coveredUpTo + 1);
                int right = min(n - 1, pos + 1);
                coveredUpTo = right + 1;
                ++added;
            }
        }

        return added;
    }
};
