class Solution {
public:
    bool isNumber(string s) {
        bool seenDigit = false;
        bool seenDot = false;
        bool seenExp = false;
        int n = s.length();
        
        for (int i = 0; i < n; ++i) {
            char c = s[i];
            
            if (isdigit(c)) {
                seenDigit = true;
            } 
            else if (c == '+' || c == '-') {
                if (i > 0 && s[i - 1] != 'e' && s[i - 1] != 'E') {
                    return false;
                }
                if (i == n - 1) {
                    return false;
                }
            } 
            else if (c == '.') {
                if (seenDot || seenExp) {
                    return false;
                }
                seenDot = true;
            } 
            else if (c == 'e' || c == 'E') {
                if (seenExp || !seenDigit || i == n - 1) {
                    return false;
                }
                seenExp = true;
                seenDigit = false; 
            } 
            else {
                return false;
            }
        }
        
        return seenDigit;
    }
};
