class Solution {
public:
    // Floor(log2(n)) + 1 table width for binary lifting
    int log(int n) {
        int x = 1, y = 0;
        while (x <= n) {
            x *= 2;
            y++;
        }
        return y;
    }

    // Farthest index >= a with value <= target
    int get_upper_bound(int a, vector<vector<int>>& v, long long target) {
        int l = a, hi = (int)v.size() - 1;
        int result = a;
        while (l <= hi) {
            int mid = l + (hi - l) / 2;
            if (v[mid][0] <= target) {
                result = mid;
                l = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return result;
    }

    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff,
                                     vector<vector<int>>& queries) {
        // Sort values while keeping original indices
        vector<vector<int>> v;
        for (int i = 0; i < n; i++) {
            v.push_back({nums[i], i});
        }
        sort(v.begin(), v.end());

        // Connected component ID per original node
        vector<int> comp(n, -1); // compnent of each node
        int cmp = 0;
        comp[v[0][1]] = 0;
        for (int i = 1; i < n; i++) {
            if (abs(v[i][0] - v[i - 1][0]) <= maxDiff) {
                comp[v[i][1]] = comp[v[i - 1][1]];
            } else {
                cmp++;
                comp[v[i][1]] = cmp;
            }
        }

        // Map original node ID -> sorted index
        vector<int> idx(n);
        for (int i = 0; i < v.size(); i++) {
            idx[v[i][1]] = i;
        }

        // Binary lifting table: 2^j-step jumps in sorted order
        vector<vector<int>> parent(n, vector<int>(log(n)));
        for (int i = 0; i < n; i++) {
            int furthest_idx_we_can_reach_in_1_jump_from_a =
                get_upper_bound(i, v, v[i][0] + maxDiff);
            parent[i][0] = furthest_idx_we_can_reach_in_1_jump_from_a;
        }
        for (int j = 1; j < parent[0].size(); j++) {
            for (int node = 0; node < n; node++) {
                parent[node][j] = parent[parent[node][j - 1]][j - 1];
            }
        }

        // Answer each query greedily with power-of-2 jumps
        vector<int> ans;
        for (auto& p : queries) {
            if (comp[p[0]] != comp[p[1]]) { // no path exist
                ans.push_back(-1);
                continue;
            } else {
                int a = idx[p[0]];
                int b = idx[p[1]];
                if (a == b) {
                    ans.push_back(0);
                    continue;
                }
                if (a > b) {
                    swap(a, b);
                }
                int curr = a;
                int jumps = 0;
                for (int j = parent[curr].size() - 1; j >= 0; j--) {
                    if (parent[curr][j] < b) {
                        curr = parent[curr][j];
                        jumps += (1 << j);
                    }
                }
                ans.push_back(jumps + 1);
            }
        }

        return ans;
    }
};