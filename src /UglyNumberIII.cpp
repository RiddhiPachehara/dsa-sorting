class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        
        long long ab = lcm(la, lb);
        long long bc = lcm(lb, lc);
        long long ac = lcm(la, lc);
        long long abc = lcm(ab, lc);
        
        long long low = 1, high = 2e9;
        
        while (low < high) {
            long long mid = low + (high - low) / 2;
            
            // Inclusion-Exclusion count of ugly numbers <= mid
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
                            
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        
        return static_cast<int>(low);
    }
};
