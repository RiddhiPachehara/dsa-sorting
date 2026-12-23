class Solution {
public:
    long long appealSum(string s) {
        const int n = static_cast<int>(s.size());
        array<int, 26> lastPos;
        lastPos.fill(-1);

        long long totalAppeal = 0;
        for (int i = 0; i < n; ++i) {
            const int c = s[i] - 'a';
            const long long leftChoices = i - lastPos[c];
            const long long rightChoices = n - i;
            totalAppeal += leftChoices * rightChoices;
            lastPos[c] = i;
        }

        return totalAppeal;
    }
};
