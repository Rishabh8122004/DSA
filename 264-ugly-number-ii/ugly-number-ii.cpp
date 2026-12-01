class Solution {
public:
    int nthUglyNumber(int n) {
        if(n == 1)return 1;
        vector<int>dp(n);
        dp[0] = 1;
        int l1 = 0,l2 = 0,l3 = 0; // respective index pointers
        for(int i = 1;i<n;i++){
            dp[i] = min(dp[l1]*2 , min(dp[l2] * 3 , dp[l3] * 5));
            if(dp[i] == dp[l1]*2)l1++;
            if(dp[i] == dp[l2]*3)l2++;
            if(dp[i] == dp[l3]*5)l3++;
        }
        return dp[n-1];
    }
};