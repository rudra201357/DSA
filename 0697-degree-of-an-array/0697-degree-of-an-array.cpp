class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {
      unordered_map<int, int> count, first, last;
        int degree = 0;

        for (int i = 0; i < nums.size(); i++) {
            int x = nums[i];
            if (first.find(x) == first.end()) {
                first[x] = i;
            }
            last[x] = i;
            count[x]++;
            degree = max(degree, count[x]);
        }

        int minLen = nums.size();
        for (auto& [num, freq] : count) {
            if (freq == degree) {
                minLen = min(minLen, last[num] - first[num] + 1);
            }
        }

        return minLen;
    }
};