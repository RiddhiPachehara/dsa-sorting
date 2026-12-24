class Solution {
public:
    int bulbSwitch(int n) {
        if (n <= 0) {
            return 0;
        }
        return static_cast<int>(std::sqrt(static_cast<double>(n)));
    }
};
