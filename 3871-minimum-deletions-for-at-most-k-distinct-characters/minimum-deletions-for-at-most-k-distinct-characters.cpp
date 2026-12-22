class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char,int>mp;
        for(int i = 0;i<s.size();i++){
            mp[s[i]] += 1;
        }
        int ans = 0;
        while(mp.size()>k){
            int min_appeared = INT_MAX;
            char ch;
            for(auto &p : mp){
                if(min_appeared > p.second){
                    ch = p.first;
                    min_appeared = p.second;
                }
            }
            ans += min_appeared;
            mp.erase(ch);
        }
        return ans;
    }
};