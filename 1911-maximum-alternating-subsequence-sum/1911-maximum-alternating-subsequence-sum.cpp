class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        int n = nums.size();

        long long even = 0, odd = 0;

        for (int i = 0; i < n; i++) {
            long long newEven = max(odd - nums[i], even);
            long long newOdd = max(even + nums[i], odd);

            even = newEven;
            odd = newOdd;
        }

        return max(even, odd);
    }
};