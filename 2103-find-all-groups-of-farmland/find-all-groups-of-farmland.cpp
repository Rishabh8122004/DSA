class Solution {
public:
    int n,m;
    void dfs(int i,int j,vector<vector<int>>&vis,vector<vector<int>>& land,int &r2,int &c2){
        int r = i;
        vis[i][j] = 1;
        while(r+1<n && land[r+1][j] == 1){
            r++;
            vis[r][j] = 1;
        }
        r2 = max(r2,r);
        c2 = j;
        if(j+1 < m && land[i][j+1] == 1)dfs(i,j+1,vis,land,r2,c2);
        return;
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        n = land.size();
        m = land[0].size();
        vector<vector<int>>vis(n,vector<int>(m));
        vector<vector<int>>ans;
        for(int i = 0;i<n;i++){
            for(int j = 0;j<m;j++){
                if(land[i][j] == 0 || vis[i][j] == 1)continue;
                int r1 = i,c1 = j,r2 = i,c2 = j;
                dfs(r1,c1,vis,land,r2,c2);
                ans.push_back({r1,c1,r2,c2});
            }
        }
        return ans;
    }
};