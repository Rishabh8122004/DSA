class Solution {
public:
    string resultingString(string s) {
        string ans = "";
        ans += s[0];
        int i = 1;
        while (i < s.size()) {
            while((i < s.size()) && (ans.size() && ((abs(ans.back()-s[i]) == 1) || (abs(ans.back()-s[i]) == 25))) ) {
                ans.pop_back();
                i++;
            }
            if(i< s.size())ans += s[i];
            i++;
        }
        return ans;
    }
};