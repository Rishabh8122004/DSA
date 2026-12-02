class Solution {
public:
    vector<int>parent;
    vector<int>rank;
    int find(int a){
        if(parent[a] == a)return a;
        return parent[a] = find(parent[a]);
    }
    void Union(int a_parent,int b_parent){
        if(a_parent == b_parent)return; // already unioned
        if(rank[a_parent] > rank[b_parent]){
            parent[b_parent] = a_parent;
        }else if(rank[a_parent] < rank[b_parent]){
            parent[a_parent] = b_parent;
        }else{
            parent[a_parent] = b_parent;
            rank[b_parent] += 1;
        }

    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        rank.resize(n,0);
        for(int i = 0;i<n;i++)parent[i] = i;
        for(auto &p : pairs){
            int a_parent = find(p[0]);
            int b_parent = find(p[1]);
            Union(a_parent,b_parent);
        }
        unordered_map<int,vector<int>>mp; // storing components 
        for(int i = 0;i<n;i++){
            int parent_i = find(i);
            mp[parent_i].push_back(i);
        }
        string ans = s;
        for(auto &p : mp){ // one component at a time;
            priority_queue<char,vector<char>, greater<char>>pq; // will keep the elements in sorted fashion
            sort(p.second.begin() , p.second.end()); // sorting the indexes
            for(auto &i : p.second){ // iterating the component to store the characters
                pq.push(s[i]);
            }
            
            for(auto &i : p.second){ // iterating the component to empty the characters in right place
                ans[i] = pq.top();
                pq.pop();
            }
        }
        return ans;
    }
};