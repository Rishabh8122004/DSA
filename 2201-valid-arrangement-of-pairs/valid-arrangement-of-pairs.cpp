class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int,int>indegree, outdegree;
        unordered_map<int,stack<int>>adj; // adjacency list
        int n = pairs.size();
        for(auto &p : pairs){
            indegree[p[1]]++;
            outdegree[p[0]]++;
            indegree[p[0]] += 0;
            outdegree[p[1]] += 0;
            adj[p[0]].push(p[1]);
        }

        int start = pairs[0][0];
        for(auto &it : adj){
            int node = it.first;
            if((outdegree[node] - indegree[node]) == 1){
                start = node;
                break;
            }
        }
        


        vector<int>path;
        stack<int>st;
        st.push(start);
        int curr;
        while(!st.empty()){
           curr = st.top();
           if(!adj[curr].empty()){
            st.push(adj[curr].top());
            adj[curr].pop();
           }else{
            path.push_back(st.top());
            st.pop();
           }
        }

        reverse(path.begin() , path.end());
        vector<vector<int>>ans;
        for(int i = 0;i<path.size()-1;i++){
            ans.push_back({path[i] , path[i+1]});
        }
        return ans;
    }
};