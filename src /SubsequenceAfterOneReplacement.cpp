class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.length());
        int m = static_cast<int>(t.length());

        
        vector<int> prefEnd(n, -1);
        int tIdx = 0;
        for (int i = 0; i < n; ++i) {
            while (tIdx < m && t[tIdx] != s[i]) {
                ++tIdx;
            }
            if (tIdx < m) {
                prefEnd[i] = tIdx;
                ++tIdx;
            } else {
                break;
            }
        }

        if (prefEnd[n - 1] != -1) {
            return true;
        }


        vector<int> sufStart(n, m);
        int rIdx = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (rIdx >= 0 && t[rIdx] != s[i]) {
                --rIdx;
            }
            if (rIdx >= 0) {
                sufStart[i] = rIdx;
                --rIdx;
            } else {
                break;
            }
        }

        for (int i = 0; i < n; ++i) {
            int leftBound = 0;
            if (i > 0) {
                if (prefEnd[i - 1] == -1) {
                    continue;
                }
                leftBound = prefEnd[i - 1] + 1;
            }

            int rightBound = m - 1;
            if (i + 1 < n) {
                if (sufStart[i + 1] == m) {
                    continue;
                }
                rightBound = sufStart[i + 1] - 1;
            }

            if (leftBound <= rightBound) {
                return true;
            }
        }

        return false;
    }
};
