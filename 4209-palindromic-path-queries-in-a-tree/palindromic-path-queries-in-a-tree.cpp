class Solution {
public:
    int n;
    unordered_map<int, vector<int>> adj;
    vector<int> tin, tout, eulerTour;
    vector<int> segmentTree;
    vector<vector<int>>AncestorTable;
    vector<int>depth;
    int cols;
    int time;
    // building euler tour
    void dfs(int node, int parent, string& s) {
        tin[node] = time;
        eulerTour[time] = (1 << (s[node] - 'a')); // enterning : 'a' = 001 , 'b' = 010 , 'c = 100 and so on....
        time++;

        for (auto& child : adj[node]) {
            if (child != parent) {
                dfs(child, node, s);
            }
        }

        tout[node] = time;
        eulerTour[time] = (1 << (s[node] - 'a')); // leaving
        time++;
        return;
    }
    // build segment tree for XOR
    void build_segmentTree(int i, int l, int r) {
        if (l == r) {
            segmentTree[i] = eulerTour[l];
            return;
        }

        int mid = l + (r - l) / 2;
        build_segmentTree(2 * i + 1, l, mid);
        build_segmentTree(2 * i + 2, mid + 1, r);

        segmentTree[i] = segmentTree[2 * i + 1] ^ segmentTree[2 * i + 2];
    }
    // segment tree point update for XOR
    void update_segmentTree(int idx, int val, int i, int l, int r) {
        if (l == r) {
            segmentTree[i] = val;
            return;
        }

        int mid = l + (r - l) / 2;
        if (idx <= mid) {
            update_segmentTree(idx, val, 2 * i + 1, l, mid);
        } else {
            update_segmentTree(idx, val, 2 * i + 2, mid + 1, r);
        }
        segmentTree[i] = segmentTree[2 * i + 1] ^ segmentTree[2 * i + 2];
        return;
    }
    // segment Tree search query XOR
    int query_segmentTree(int start, int end, int i, int l, int r) {
        if (l > end || r < start)
            return 0;

        if (l >= start && r <= end)
            return segmentTree[i];

        int mid = l + (r - l) / 2;
        return query_segmentTree(start, end, 2 * i + 1, l, mid) ^
               query_segmentTree(start, end, 2 * i + 2, mid + 1, r);
    }
    void build_depth(int node, int parent, int d){
        AncestorTable[node][0] = parent;
        depth[node] = d;
        for(auto& child:adj[node]){
            if(child != parent){
                build_depth(child, node, d+1);
            }
        }
        return;
    }
    void build_ancestorTable(){
        for(int j = 1;j<cols;j++){
            for(int node = 0;node<n;node++){
                if(AncestorTable[node][j-1] != -1)
                AncestorTable[node][j] = AncestorTable[AncestorTable[node][j-1]][j-1];
            }
        }
    }
    int get_lca(int u, int v){
        if(depth[u] < depth[v])swap(u,v);
        int k = depth[u]-depth[v];

        for(int j = 0;j<cols;j++){
            if(k & (1<<j)){
                u = AncestorTable[u][j];
            }
        }

        if(u == v)return u;

        for(int j = cols-1;j >= 0;j--){
            if(AncestorTable[u][j] == -1)continue;

            if(AncestorTable[u][j] != AncestorTable[v][j]){
                u = AncestorTable[u][j];
                v = AncestorTable[v][j];
            }
        }
        return AncestorTable[u][0];
    }
    vector<bool> palindromePath(int n, vector<vector<int>>& edges, string s, vector<string>& queries) {
        this->n = n;

        for (auto& edge : edges) {
            int u = edge[0], v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        cols = log2(n)+1;
        AncestorTable.resize(n , vector<int>(cols, -1));
        depth.resize(n+1, 0);
        build_depth(0, -1, 0);
        build_ancestorTable();
        tin.resize(n, 0);    // in time of a node
        tout.resize(n, 0);   // out time of a node
        eulerTour.resize(2 * n, 0); // node at time t (each node have in time and out-time hence 2*n)
        time = 0;            // timer
        dfs(0, -1, s);

        // segment for eulerTool array
        int N = 2 * n;
        segmentTree.resize(4 * N, 0); // segment tree build on array of size 'n' is of size 4*n
        build_segmentTree(0, 0, N - 1);

        vector<bool> result;
        for (string& q : queries) {
            stringstream ss(q);
            string type;
            ss >> type;

            if (type == "update") { // update ui c
                int node;
                char c;

                ss >> node >> c;

                int charValue = (1 << (c-'a')); 
                s[node] = c;
                update_segmentTree(tin[node] , charValue, 0, 0, 2*n-1);
                update_segmentTree(tout[node], charValue, 0, 0, 2*n-1);
            }
            else{ // query Ui, Vi
                int u, v;
                ss >> u >> v;
                int lcaNode = get_lca(u,v);
                char ch = s[lcaNode];
                int charValue = (1<<(ch-'a'));
                int mask = query_segmentTree(0, tin[u], 0, 0, 2*n-1) ^ query_segmentTree(0, tin[v], 0, 0, 2*n-1) ^ charValue;
                result.push_back((mask & (mask - 1)) == 0);
            }
        }
        return result;
    }
};