class Solution {
public:
    void solve(int i, vector<int>& candidates, int target,
               vector<int>& current, vector<vector<int>>& ans) {

        // Target achieved
        if (target == 0) {
            ans.push_back(current);
            return;
        }

        // No more candidates
        if (i == candidates.size() || target < 0) {
            return;
        }

        // Take candidates[i]
        current.push_back(candidates[i]);

        solve(i, candidates, target - candidates[i],
              current, ans);

        current.pop_back();

        // Don't take candidates[i]
        solve(i + 1, candidates, target,
              current, ans);
    }

    vector<vector<int>> combinationSum(vector<int>& candidates,
                                        int target) {
        vector<vector<int>> ans;
        vector<int> current;

        solve(0, candidates, target, current, ans);

        return ans;
    }
};