class Solution {
public:
    long long appealSum(string s) {
        int n = s.size(); 
        vector<int>l(n,-1),r(n,n);
        vector<int>v(26,-1);
        for(int i = 0;i<n;i++){
            l[i] = v[s[i]-'a'];
            v[s[i]-'a'] = i;
        }
        long long ans = 0;
        for(int i = 0;i<n;i++){
            long long left = i-l[i];
            long long right = n-i;
            ans += (left*right);
        }
        return ans;
    }
};