class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int>pre(n,1),suff(n,1);
        int curr = nums[1]-nums[0];
        pre[0] = 1;pre[1] = 2;
        for(int i = 2;i<n;i++){
            if(nums[i]-nums[i-1] == curr){
                pre[i] = pre[i-1]+1;
            }else{
                curr = nums[i]-nums[i-1];
                pre[i] = 2;
            }
        }
        suff[n-1] = 1;suff[n-2] = 2;
        curr = nums[n-2]-nums[n-1];
        for(int i = n-3;i>=0;i--){
            if(nums[i]-nums[i+1] == curr){
                suff[i] = suff[i+1]+1;
            }else{
                curr = nums[i]-nums[i+1];
                suff[i] = 2;
            }
        }
        int ans = 1;
        for(int i = 0;i<n;i++){
            ans = max(ans,max(pre[i],suff[i]));
            if(i == 0){
                if(nums[1]-nums[0] != nums[2]-nums[1]){
                    ans = max(ans, 1+suff[1]);
                }
            }
            else if(i == n-1){
                if(nums[n-2]-nums[n-1] != nums[n-3]-nums[n-2]){
                    ans = max(ans,1+pre[n-2]);
                }
            }
            else{
                long long diff = 1LL * (nums[i-1]-nums[i+1]);
                if(diff %2 == 0){
                    long long d = diff/2;
                    int leftLen = pre[i-1];
                    int rightLen = suff[i+1];

                    bool okLeft = (i-2 < 0) || (1LL * nums[i-2] - nums[i-1] == d);
                    bool okRight = (i+2 >= n) || (1LL * nums[i+1] - nums[i+2] == d);

                    int bridged = 1 + (okLeft ? leftLen : 1) + (okRight ? rightLen : 1);

                    ans = max(ans,bridged);
                }
                ans = max(ans, 1+ suff[i+1]);
                ans = max(ans,pre[i-1]+1);
            }
        }
        return ans;
    }
};