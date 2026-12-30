class TreeAncestor {
public:
    vector<vector<int>>up; // this will be our binary lifting vector which resembles the kth parent of a node
    vector<int>pow;
    int log(int n){
        int x = 0;
        int y = 1;
        while(y <= n){
            y*=2;
            x++;
        }
        return x;
    }
    TreeAncestor(int n, vector<int>& parent) {
        int l = log(n);
        pow.resize(l+1);
        int x = 1;
        for(int i = 0;i<=l;i++){
            pow[i] = x;
            x*=2;
        }
        up.resize(n,vector<int>(l,-1));
        for(int i = 0;i<parent.size();i++){
            up[i][0] = parent[i];
        }
        for(int j = 1;j<l;j++){
            for(int node = 0;node<n;node++){
                if(up[node][j-1] != -1){
                    up[node][j] = up[up[node][j-1]][j-1];
                }
            }
        }
        // for(int i = 0;i<up.size();i++){
        //     for(int j = 0;j<up[i].size();j++){
        //         cout<<up[i][j]<<"  ";
        //     }
        //     cout<<endl;
        // }
    }
    
    int getKthAncestor(int node, int k) {
        int l = log(k);
        if((l-1>=up[0].size()) || (up[node][l-1] == -1))return -1;
        if(pow[l-1] == k){
            return up[node][l-1];
        }
        return getKthAncestor(up[node][l-1],k-pow[l-1]);
    }
};

/**
 * Your TreeAncestor object will be instantiated and called as such:
 * TreeAncestor* obj = new TreeAncestor(n, parent);
 * int param_1 = obj->getKthAncestor(node,k);
 */