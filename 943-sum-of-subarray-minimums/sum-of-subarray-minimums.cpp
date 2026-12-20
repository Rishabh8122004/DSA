class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        vector<int>nsl(n,-1),nsr(n,n);
        stack<int>st;
        for(int i = 0;i<n;i++){
            while(!st.empty() && (arr[st.top()] >= arr[i]) )st.pop();
            if(st.empty()){
                nsl[i] = -1;
            }else{
                nsl[i] = st.top();
            }
            st.push(i);
        }
        while(st.size())st.pop();
        for(int i = n-1;i>=0;i--){
            while(!st.empty() && (arr[st.top()] > arr[i]) )st.pop();
            if(st.empty()){
                nsr[i] = n;
            }else{
                nsr[i] = st.top();
            }
            st.push(i);
        }
        long long ans = 0,mod = 1e9+7;
        for(int i = 0;i<n;i++){
            long long ls = i - nsl[i];
            long long rs = nsr[i] - i;

            ans = (ans + ((1LL * arr[i]) * (ls * rs)) % mod) % mod;
        }
        return ans;
    }
};