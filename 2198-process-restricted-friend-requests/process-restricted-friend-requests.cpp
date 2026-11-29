class Solution {
public:
    vector<int> parent;
    vector<int> rank;
    int find(int x) {
        if (parent[x] == x)
            return x;
        return parent[x] = find(parent[x]);
    }
    void Union(int u, int v) {
        int u_parent = find(u), v_parent = find(v);
        if (u_parent == v_parent)
            return;
        if (rank[u_parent] > rank[v_parent]) {
            parent[v_parent] = u_parent;
        } else if (rank[v_parent] > rank[u_parent]) {
            parent[u_parent] = v_parent;
        } else {
            parent[v_parent] = u_parent;
            rank[u_parent] += 1;
        }
        return;
    }
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<vector<int>> check(n, vector<int>(n, 1));
        for (auto& p : restrictions) {
            check[p[0]][p[1]] = 0;
            check[p[1]][p[0]] = 0;
        }

        vector<bool> result;
        for (auto& p : requests) {
            int u = p[0], v = p[1];
            int rootU = find(u);
            int rootV = find(v);
            bool canBeFriends = true;
            if (rootU != rootV) {
                for (auto& restriction : restrictions) {
                    int rootX = find(restriction[0]);
                    int rootY = find(restriction[1]);

                    if ((rootX == rootU && rootY == rootV) ||
                        (rootX == rootV && rootY == rootU)) {
                        canBeFriends = false;
                        break;
                    }
                }
            }

            if (canBeFriends) {
                Union(u, v);
            }

            result.push_back(canBeFriends);
        }
        return result;
    }
};