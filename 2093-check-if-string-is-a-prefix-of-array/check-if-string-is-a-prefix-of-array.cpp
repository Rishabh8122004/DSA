class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int j = 0,n = s.size();
        for(int i = 0;i<words.size();i++){
            string x = words[i];
            if((x.size() > (n-j) )|| (x != s.substr(j,x.size()))){
                return false;
            }
            j+=x.size();
            if(j >= n)return true;
        }
        return false;
    }
};