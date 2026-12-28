class Solution {
public:
    vector<vector<long long>> dp;

    long long solve(int i, int flag, vector<int>& nums) {
        int n = nums.size();

        if (i >= n)
            return 0;

        if (dp[i][flag] != -1)
            return dp[i][flag];

        long long val = nums[i];

        if (flag == 1)
            val = -val;

        long long take = val + solve(i + 1, 1 - flag, nums);

        long long skip = solve(i + 1, flag, nums);

        return dp[i][flag] = max(take, skip);
    }

    long long maxAlternatingSum(vector<int>& nums) {
        int n = nums.size();

        dp.assign(n, vector<long long>(2, -1));

        return solve(0, 0, nums);
    }
};