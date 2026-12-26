class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int>v(101,0);
        for(int i = 0;i<bulbs.size();i++){
            v[bulbs[i]] = (v[bulbs[i]] == 1? 0:1);
        }
        vector<int>ans;
        for(int i = 0;i<v.size();i++){
            if(v[i])ans.push_back(i);
        }
        return ans;
    }
};