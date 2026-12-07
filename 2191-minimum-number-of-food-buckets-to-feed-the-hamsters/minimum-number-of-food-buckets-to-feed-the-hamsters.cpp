class Solution {
public:
    int minimumBuckets(string h) {
        int ans = 0;
        int n = h.size();
        for (int i = 0; i < n; i++) {
            if (h[i] == 'H') {
                if((i > 0) && (h[i-1] == '-'))continue;
                if (((i == 0) && (i + 1 < n) && (h[i + 1] == 'H')) ||
                    ((i == n - 1) && (i - 1 >= 0) && (h[i - 1] == 'H'))) {
                    return -1;
                }
                if(i == 0){
                    if(h[i+1] == '.'){
                        h[i+1] = '-';
                        ans++;
                    }
                    else return -1;
                }
                if(i == n-1){
                    if(h[i-1] == '.'){
                        h[i-1] = '-';
                        ans++;
                    }
                    else if(h[i-1] == 'H')return -1;
                }
                if(i > 0 && i < n-1){
                    if(h[i-1] == '-'){
                        continue;
                    }
                    else if(h[i-1] == 'H'){
                        if(h[i+1] == 'H')return -1;
                        h[i+1] = '-';
                        ans++;
                    }
                    else if(h[i-1] == '.'){
                        if(h[i+1] == '.'){
                            h[i+1] = '-';
                            ans++;
                        }
                        else {
                            h[i-1] = '-';
                            ans++;
                        }
                    }
                }
            }
           // cout<<i<<"  "<<ans<<endl;
        }
        return ans;
    }
};