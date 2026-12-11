class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m)
            return false;
        int i = 0;
        vector<int> pre(n, m), suff(n, -1);
        int j = 0;
        for (int i = 0; i < n; i++) {
            while ((j < m) && (t[j] != s[i]))
                j++;
            pre[i] = j;
            j++;
            if (j == m)
                break;
        }
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while ((j >= 0) && (t[j] != s[i]))
                j--;
            suff[i] = j;
            j--;
            if (j == -1)
                break;
        }
        if (suff[0] >= 0)
            return true;
        if (pre[n - 1] <= m - 1)
            return true;
        int leftEnd, rightEnd;
        for (int i = 0; i < n; i++) {
            leftEnd =
                (i == 0 ? -1 : pre[i - 1]); // s[0...i-1] completed where in t ?
            rightEnd =
                (i == n - 1
                     ? m
                     : suff[i + 1]); // s[i+1 ... n-1] starts from where in t ?
            // if both substring has a gap between them of at least one
            // character , we can replace this character to obtain a subsequence
            // in t
            if (leftEnd + 1 < rightEnd)
                return true;
        }
        return false;
    }
};