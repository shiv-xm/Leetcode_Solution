class Solution {
public:
    long long maxBalancedSubsequenceSum(vector<int>& nums) {
        int n = nums.size();
        map<int, long long> mp;
        long long ans = LLONG_MIN;

        for(int i = 0; i < n; i++) {
            int key = nums[i] - i;
            long long sum = nums[i];

            auto it = mp.upper_bound(key);

            if(it != mp.begin()) {
                it--;
                sum += max(0LL, it->second);
            }

            ans = max(ans, sum);

            if(mp.count(key) && mp[key] >= sum)
                continue;

            mp[key] = sum;

            it = mp.upper_bound(key);

            while(it != mp.end() && it->second <= sum) {
                it = mp.erase(it);
            }
        }

        return ans;
    }
};