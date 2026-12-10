class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int,int>mp;
        for(int i = 0;i<n;i++)mp[nums[i]] = i;
        for(auto &p : operations){
            mp[p[1]] = mp[p[0]];
            mp[p[0]] = -1;
        }
        for(auto &it : mp){
            if(it.second != -1)
            nums[it.second] = it.first;
        }
        return nums;
    }
};