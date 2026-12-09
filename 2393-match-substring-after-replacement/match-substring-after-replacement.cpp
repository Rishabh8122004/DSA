class Solution {
public:
    unordered_map<char,unordered_set<char>>mp;
    bool check(string &s , int &start , int &end , string &sub){
        int j = 0;
        for(int i = start;i<=end;i++){
            if(sub[j] != s[i]){
                if(mp[sub[j]].find(s[i]) == mp[sub[j]].end()){
                    return false;
                }
            }
            j++;
        }
        return true;
    }
    bool matchReplacement(string s, string sub, vector<vector<char>>& m) {
        for(auto &p: m){
            mp[p[0]].insert(p[1]);
        }
        int start = 0,end = sub.size()-1;
        while(end <= s.size()-1){
            if(check(s,start,end,sub))return true;
            start++;
            end++;
        }
        return false;
    }
};