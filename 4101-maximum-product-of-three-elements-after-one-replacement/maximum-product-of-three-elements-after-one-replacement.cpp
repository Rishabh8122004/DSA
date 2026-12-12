class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        for(int i = 0;i<nums.size();i++){
            nums[i] = abs(nums[i]);
        }
        sort(nums.begin(),nums.end());
        return 1LL*nums[nums.size()-1]*nums[nums.size()-2]*100000;
    }
};