class Solution {
public:
    long long getMinsum(vector<int>&arr){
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
        long long ans = 0;
        for(int i = 0;i<n;i++){
            long long ls = i - nsl[i];
            long long rs = nsr[i] - i;

            ans = (ans + ((1LL * arr[i]) * (ls * rs)));
        }
        return ans;
    }
    long long getMaxsum(vector<int>&arr){
        int n = arr.size();
        vector<int>nll(n,-1),nlr(n,n);// nll = next largest to left
        stack<int>st;
        for(int i = 0;i<n;i++){
            while(!st.empty() && (arr[st.top()] <= arr[i]) )st.pop();
            if(st.empty()){
                nll[i] = -1;
            }else{
                nll[i] = st.top();
            }
            st.push(i);
        }
        while(st.size())st.pop();
        for(int i = n-1;i>=0;i--){
            while(!st.empty() && (arr[st.top()] < arr[i]) )st.pop();
            if(st.empty()){
                nlr[i] = n;
            }else{
                nlr[i] = st.top();
            }
            st.push(i);
        }
        long long ans = 0;
        for(int i = 0;i<n;i++){
            long long ls = i - nll[i];
            long long rs = nlr[i] - i;

            ans = (ans + ((1LL * arr[i]) * (ls * rs)));
        }
        return ans;
    }
    long long subArrayRanges(vector<int>& arr) {
        long long min_sum = getMinsum(arr);
        long long max_sum = getMaxsum(arr);
        return max_sum - min_sum;
    }
};