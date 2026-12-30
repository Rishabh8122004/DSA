class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string,int>mp;
        for(string &s: arr){
            mp[s] += 1;
        }
        int dc = 0;
        for(string& s:arr){
            if(mp[s] == 1){
                dc++;
                if(dc == k)return s;
            }
        }
        return "";
    }
};