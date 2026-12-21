class Solution {
public:
    int offset = 999; // because difference can be negetive 
    int dp[41][41][1999];
    bool isdigit(char ch){
        return (ch >= '0' && ch <= '9');
    }
    bool isAlphabet(char ch){
        return (ch >= 'a' && ch <= 'z');
    }
    bool solve(int i,int j,int diff,string &s1,string &s2){
        if(i == s1.size() && j == s2.size()){
            return diff == 0;
        }

        if(dp[i][j][diff+offset] != -1)return dp[i][j][diff+offset];
        if(i < s1.size() && isdigit(s1[i])){
            int num = 0;
            for(int k = i;k<s1.size() && k < i+3 && isdigit(s1[k]); k++){
                num = num*10 + (s1[k]-'0');
                if(solve(k+1, j, diff + num, s1, s2))return dp[i][j][diff + offset] = true;
            }
        }

        if(j < s2.size() && isdigit(s2[j])){
            int num = 0;
            for(int k = j;k<s2.size() && k < j+3 && isdigit(s2[k]); k++){
                num = num*10 + (s2[k]-'0');
                if(solve(i, k+1, diff - num, s1, s2))return dp[i][j][diff + offset] = true;
            }
        }

        if(diff > 0 && j<s2.size() && isAlphabet(s2[j])){
            if(solve(i, j+1, diff-1, s1, s2)){
                return dp[i][j][diff + offset] = true;
            }
        }

        if(diff < 0 && i<s1.size() && isAlphabet(s1[i])){
            if(solve(i+1, j, diff+1, s1, s2)){
                return dp[i][j][diff + offset] = true;
            }
        }

        if(diff == 0 && i < s1.size() && j < s2.size()){
            if(s1[i] == s2[j] &&  solve(i+1,j+1,diff,s1,s2)){
                return dp[i][j][diff + offset] = true;
            }
        }
        return dp[i][j][diff + offset] = false;
    }
    bool possiblyEquals(string s1, string s2) {
        memset(dp,-1,sizeof(dp));
        return solve(0,0,0,s1,s2);
    }
};