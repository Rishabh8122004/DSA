class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int>pre(n,1),suff(n,1);
        for(int i = 1;i<n;i++){
            if(nums[i] >= nums[i-1]){
                pre[i] += pre[i-1];
            }
        }
        for(int i = n-2;i>=0;i--){
            if(nums[i] <= nums[i+1]){
                suff[i] += suff[i+1];
            }
        }
        int ans = suff[0];
        for(int i = 0;i<n;i++){
            if(i == 0){
                if(i+1<n && nums[i] > nums[i+1]){
                    ans = max(ans,1+suff[i+1]);
                }else{
                    ans = max(ans,suff[i]);
                }
            }else if(i == n-1){
                if(i-1 >= 0 && nums[i] < nums[i-1]){
                    ans = max(ans,1+pre[i-1]);
                }else ans = max(ans,pre[i]);
            }else{
                ans = max(ans,pre[i]);
                if(nums[i]>nums[i+1]){
                    ans = max(ans,1+suff[i+1]+(nums[i-1]<=nums[i+1]?pre[i-1]:0));
                }
                if(nums[i] < nums[i-1]){
                    ans = max(ans,1+pre[i-1]+(nums[i+1]>=nums[i-1]?suff[i+1]:0));
                }
            }
        }
        return ans;
    }
};