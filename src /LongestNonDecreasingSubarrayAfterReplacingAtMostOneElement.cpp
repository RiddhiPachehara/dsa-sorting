class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        vector<int> endLen(n, 1);
        vector<int> startLen(n, 1);
        int ans = 1;

        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                endLen[i] = endLen[i - 1] + 1;
            }
            ans = max(ans, endLen[i]);
        }

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                startLen[i] = startLen[i + 1] + 1;
            }
        }

        for (int i = 0; i < n; ++i) {
            int leftRun = (i > 0) ? endLen[i - 1] : 0;
            int rightRun = (i + 1 < n) ? startLen[i + 1] : 0;

            ans = max(ans, leftRun + 1);
            ans = max(ans, rightRun + 1);

            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, leftRun + 1 + rightRun);
            }
        }

        return ans;
    }
};
