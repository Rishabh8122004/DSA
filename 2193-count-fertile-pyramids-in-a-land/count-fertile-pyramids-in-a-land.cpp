class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        vector<vector<int>> dp(n, vector<int>(m, 0));
        int ans = 0;
        for (int i = n - 1; i >= 0; i--) {
            for (int j = 0; j < m; j++) {
                if (i + 1 < n && grid[i][j] == 1) {
                    if ((j > 0 && j < m - 1) && dp[i + 1][j - 1] >= 1 &&
                        dp[i + 1][j] >= 1 && dp[i + 1][j + 1] >= 1) {
                        // cout<<i << " "<< j<<" ";
                        dp[i][j] = min(dp[i + 1][j - 1],
                                       min(dp[i + 1][j], dp[i + 1][j + 1])) +
                                   1;
                        ans += dp[i][j] - 1;
                        // cout<<ans<<endl;
                    } else
                        dp[i][j] = grid[i][j];
                } else {
                    dp[i][j] = grid[i][j];
                }
            }
        }
        // cout<<endl;
        dp = vector<vector<int>>(n, vector<int>(m, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (i - 1 >= 0 && grid[i][j] == 1) {
                    if ((j > 0 && j < m - 1) && dp[i - 1][j - 1] >= 1 &&
                        dp[i - 1][j] >= 1 && dp[i - 1][j + 1] >= 1) {
                        // cout<<i << " "<< j<<endl;
                        dp[i][j] = min(dp[i - 1][j - 1],
                                       min(dp[i - 1][j], dp[i - 1][j + 1])) +
                                   1;
                        ans += dp[i][j] - 1;
                    } else
                        dp[i][j] = grid[i][j];
                } else {
                    dp[i][j] = grid[i][j];
                }
            }
        }
        return ans;
    }
};