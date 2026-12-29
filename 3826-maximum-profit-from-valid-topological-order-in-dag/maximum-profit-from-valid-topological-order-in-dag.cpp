class Solution {
public:
    int memo[1 << 22];
    int solve(int mask , int &n, vector<int>&indegree , unordered_map<int,vector<int>>&adj,vector<int>&score){
        if(mask == (1<<n)-1)return 0;

        if(memo[mask] != -1)return memo[mask];

        int ans = INT_MIN, pos = __builtin_popcount(mask) + 1;
        for(int i = 0;i<n;i++){
            if(mask & (1<<i))continue;
            if(indegree[i]) continue;

            for(int j = 0;j<adj[i].size();j++){
                indegree[adj[i][j]]--;
            }

            ans = max(ans, (pos*score[i]) + solve((mask|(1<<i)), n, indegree, adj, score));
            for(int j = 0;j<adj[i].size();j++){
                indegree[adj[i][j]]++;
            }
        }
        return memo[mask] = ans;
    }
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        unordered_map<int,vector<int>>adj;
        vector<int>indegree(n,0);
        for(int i = 0;i<edges.size();i++){
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
            indegree[v]++;
        }
        memset(memo,-1,sizeof(memo));
        return solve(0,n,indegree,adj,score);
    }
};