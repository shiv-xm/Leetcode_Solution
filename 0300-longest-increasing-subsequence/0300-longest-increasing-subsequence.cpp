class Solution {
public:
    int n;
    vector<vector<int>> dp;

    int solve(int i, int p, vector<int>& nums) {
        if (i >= n) return 0;

        if (dp[i][p+1] != -1)
            return dp[i][p+1];

        int take = 0;
        int skip = solve(i+1, p, nums);

        if (p == -1 || nums[i] > nums[p]) {
            take = 1 + solve(i+1, i, nums);
        }

        return dp[i][p+1] = max(take, skip);
    }

    int lengthOfLIS(vector<int>& nums) {
        n = nums.size();

        dp.assign(n, vector<int>(n+1, -1));

        return solve(0, -1, nums);
    }
};