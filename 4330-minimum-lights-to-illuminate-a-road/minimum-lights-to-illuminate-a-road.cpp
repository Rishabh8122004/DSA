class Solution {
public:
    int minLights(vector<int>& l) {
        int x = -1;
        vector<int>v(l.size());
        for(int i = 0;i<l.size();i++){
            if(l[i] != 0) x = max(x,i+l[i]);
            if(x>=i){
                v[i] = 1;
            }
        }
        x = l.size();
        for(int i = l.size()-1;i>=0;i--){
            if(l[i] != 0) x = min(x,i-l[i]);
            if(x<=i){
                v[i] = 1;
            }
        }
        //for(auto a:v)cout<<a<<" ";
        int ans = 0;
        for(int i = 0;i<v.size();i++){
            if(v[i] == 0){
                ans++;
                v[i] = 1;
                if(i+1<v.size())v[i+1] = 1;
                if(i+2<v.size())v[i+2] = 1;
            }
        }
        return ans;
    }
};