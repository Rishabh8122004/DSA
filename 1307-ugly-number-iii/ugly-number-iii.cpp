class Solution {
public:
    typedef long long ll;
    
    ll gcd(ll a, ll b) {
        if (b == 0) return a;
        return gcd(b, a % b);
    }
    
    ll lcm(ll a, ll b) {
        return (a / gcd(a, b)) * b;
    }
    
    int nthUglyNumber(int nn, int aa, int bb, int cc) {
        ll n = nn, a = aa, b = bb, c = cc;
        ll lo = 1, hi = n * min(a,min(b,c));
        ll ans = hi;
        
        ll ab = lcm(a, b);
        ll bc = lcm(b, c);
        ll ca = lcm(c, a);
        ll abc = lcm(a, bc);
        
        while (lo <= hi) {
            ll mid = lo + (hi - lo) / 2;
            ll count = (mid / a + mid / b + mid / c) 
                     - (mid / ab + mid / bc + mid / ca) 
                     + (mid / abc);
            
            if (count >= n) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return ans;
    }
};