class Solution {
public:
    int secondHighest(string s) {
        int ans = -1;int m = -1;
        for(char &ch : s){
            if(ch >= '0' && ch <= '9'){
                if(m < (ch-'0')){
                    ans = m;
                    m = ch-'0';
                }
                else if(ans < (ch-'0')){
                    if(m != (ch-'0'))
                        ans = (ch-'0');
                }
            }
        }
        return ans;
    }
};