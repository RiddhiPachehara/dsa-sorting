class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        vector<int> leftLen(n, 1);
        vector<long long> leftDiff(n, 0);
        int ans = 1;

        for (int i = 0; i < n; ++i) {
            if (i == 0) {
                leftLen[i] = 1;
            } else if (i == 1) {
                leftLen[i] = 2;
                leftDiff[i] = static_cast<long long>(nums[1]) - nums[0];
            } else {
                long long diff = static_cast<long long>(nums[i]) - nums[i - 1];
                if (diff == leftDiff[i - 1]) {
                    leftLen[i] = leftLen[i - 1] + 1;
                } else {
                    leftLen[i] = 2;
                }
                leftDiff[i] = diff;
            }
            ans = max(ans, leftLen[i]);
        }

        vector<int> rightLen(n, 1);
        vector<long long> rightDiff(n, 0);

        for (int i = n - 1; i >= 0; --i) {
            if (i == n - 1) {
                rightLen[i] = 1;
            } else if (i == n - 2) {
                rightLen[i] = 2;
                rightDiff[i] = static_cast<long long>(nums[n - 1]) - nums[n - 2];
            } else {
                long long diff = static_cast<long long>(nums[i + 1]) - nums[i];
                if (diff == rightDiff[i + 1]) {
                    rightLen[i] = rightLen[i + 1] + 1;
                } else {
                    rightLen[i] = 2;
                }
                rightDiff[i] = diff;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                ans = max(ans, leftLen[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, rightLen[i + 1] + 1);
            }

            
            if (i > 0 && i + 1 < n) {
                long long span = static_cast<long long>(nums[i + 1]) - nums[i - 1];
                if (span % 2 == 0) {
                    long long d = span / 2;

                    int leftPart = 1;
                    if (i - 1 > 0 && leftDiff[i - 1] == d) {
                        leftPart = leftLen[i - 1];
                    }

                    int rightPart = 1;
                    if (i + 1 < n - 1 && rightDiff[i + 1] == d) {
                        rightPart = rightLen[i + 1];
                    }

                    ans = max(ans, leftPart + 1 + rightPart);
                }
            }
        }

        return ans;
    }
};
