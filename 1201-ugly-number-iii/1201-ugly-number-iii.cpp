class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
       long la = a, lb = b, lc = c;
        
        // Precompute Least Common Multiples (LCM) using long to prevent overflow
        long ab = std::lcm(la, lb);
        long ac = std::lcm(la, lc);
        long bc = std::lcm(lb, lc);
        long abc = std::lcm(la, bc);
        
        // Search space: [1, 2 * 10^9] based on problem constraints
        long low = 1;
        long high = 2000000000; 
        
        while (low < high) {
            long mid = low + (high - low) / 2;
            
            // Count how many numbers <= mid are divisible by a, b, or c
            long count = (mid / la) + (mid / lb) + (mid / lc)
                       - (mid / ab) - (mid / ac) - (mid / bc)
                       + (mid / abc);
            
            if (count >= n) {
                high = mid; // mid could be the answer, search left half
            } else {
                low = mid + 1; // Need a larger number, search right half
            }
        }
        
        return static_cast<int>(low);
    }
};