class Solution {
public:
    typedef long long ll;
    long long n, K;
    vector<long long> nums_prefix, cost_prefix;
    vector<long long> dp;

    long long solve(int l) {
        if (l == n)
            return 0;
        if (dp[l] != LLONG_MAX)
            return dp[l];

        long long best = LLONG_MAX;

        ll costBeforeStart = (l > 0) ? cost_prefix[l - 1] : 0;
        ll remainingCostSum = cost_prefix[n - 1] - costBeforeStart; //[l ... n-1] ka cost sum milgaya

        for (int r = l; r < n; r++) {
            ll subarrayCostSum = cost_prefix[r] - costBeforeStart; // l ... r ka cost sum

            // current subarray l ... r = X+Y
            ll currSubArrayCost = (nums_prefix[r] * subarrayCostSum) + (K * remainingCostSum);

            best = min(best, currSubArrayCost + solve(r + 1));
        }
        return dp[l] = best;
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n = nums.size();
        K = k;

        nums_prefix.assign(n, 0);
        cost_prefix.assign(n, 0);
        dp.assign(n, LLONG_MAX);

        for (int i = 0; i < n; i++) {
            nums_prefix[i] = nums[i];
            cost_prefix[i] = cost[i];
            if (i > 0) {
                nums_prefix[i] += nums_prefix[i - 1];
                cost_prefix[i] += cost_prefix[i - 1];
            }
        }
        return solve(0);
    }
};