class Solution {
public:
    int offset = 999; // because difference can be negetive 
    unordered_map<string,bool>dp;
    bool isdigit(char ch){
        return (ch >= '0' && ch <= '9');
    }
    bool isAlphabet(char ch){
        return (ch >= 'a' && ch <= 'z');
    }
    string toString(int i,int j,int diff){
        return to_string(i) + '_' + to_string(j) + '_' + to_string(diff+offset);
    }
    bool solve(int i,int j,int diff,string &s1,string &s2){
        if(i == s1.size() && j == s2.size()){
            return diff == 0;
        }
        string state = toString(i,j,diff);
        if(dp.find(state) != dp.end())return dp[state];
        if(i < s1.size() && isdigit(s1[i])){
            int num = 0;
            for(int k = i;k<s1.size() && k < i+3 && isdigit(s1[k]); k++){
                num = num*10 + (s1[k]-'0');
                if(solve(k+1, j, diff + num, s1, s2))return dp[state] = true;
            }
        }

        if(j < s2.size() && isdigit(s2[j])){
            int num = 0;
            for(int k = j;k<s2.size() && k < j+3 && isdigit(s2[k]); k++){
                num = num*10 + (s2[k]-'0');
                if(solve(i, k+1, diff - num, s1, s2))return dp[state] = true;
            }
        }

        if(diff > 0 && j<s2.size() && isAlphabet(s2[j])){
            if(solve(i, j+1, diff-1, s1, s2)){
                return dp[state] = true;
            }
        }

        if(diff < 0 && i<s1.size() && isAlphabet(s1[i])){
            if(solve(i+1, j, diff+1, s1, s2)){
                return dp[state] = true;
            }
        }

        if(diff == 0 && i < s1.size() && j < s2.size()){
            if(s1[i] == s2[j] &&  solve(i+1,j+1,diff,s1,s2)){
                return dp[state] = true;
            }
        }
        return dp[state] = false;
    }
    bool possiblyEquals(string s1, string s2) {
        return solve(0,0,0,s1,s2);
    }
};