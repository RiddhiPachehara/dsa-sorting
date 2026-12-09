class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = static_cast<int>(s.length());
        int m = static_cast<int>(sub.length());
        if (m > n) {
            return false;
        }

        bool canMap[256][256] = {false};
        for (const auto& mapPair : mappings) {
            unsigned char oldChar = static_cast<unsigned char>(mapPair[0]);
            unsigned char newChar = static_cast<unsigned char>(mapPair[1]);
            canMap[oldChar][newChar] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char target = static_cast<unsigned char>(s[i + j]);
                unsigned char source = static_cast<unsigned char>(sub[j]);
                if (source != target && !canMap[source][target]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};
