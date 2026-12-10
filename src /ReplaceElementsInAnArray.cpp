class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        constexpr int MAX_VAL = 1000000;
        vector<int> pos(MAX_VAL + 1, -1);

        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; ++i) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            int idx = pos[oldVal];

            nums[idx] = newVal;
            pos[oldVal] = -1;
            pos[newVal] = idx;
        }

        return nums;
    }
};
