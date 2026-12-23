class Solution {
public:
    long long appealSum(string s) {
        int n = s.size(); 
        vector<int>v(26,-1);
        long long ans = 0;
        for(int i = 0;i<n;i++){
            long long left = i-v[s[i]-'a'];
            long long right = n-i;
            ans += (left*right);
            v[s[i]-'a'] = i;
        }
        return ans;
    }
};