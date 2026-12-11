class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        // 1. Check if s is already a subsequence of t (0 replacements)
        int p = 0;
        for (int q = 0; q < m && p < n; ++q) {
            if (s[p] == t[q]) ++p;
        }
        if (p == n) return true;

        // 2. pref[i]: smallest exclusive end index in t after matching s[0..i-1]
        vector<int> pref(n + 1, m + 1);
        pref[0] = 0;
        int t_idx = 0;
        for (int i = 0; i < n; ++i) {
            while (t_idx < m && t[t_idx] != s[i]) {
                ++t_idx;
            }
            if (t_idx == m) break;
            ++t_idx;
            pref[i + 1] = t_idx;
        }

        // 3. suff[i]: largest index in t where matching s[i..n-1] can begin
        vector<int> suff(n + 1, -1);
        suff[n] = m;
        int r_idx = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (r_idx >= 0 && t[r_idx] != s[i]) {
                --r_idx;
            }
            if (r_idx < 0) break;
            suff[i] = r_idx;
            --r_idx;
        }

        // 4. Try replacing s[i] with any character at some index k in [left, right]
        for (int i = 0; i < n; ++i) {
            int left = pref[i];
            int right = suff[i + 1] - 1;
            if (left <= right) {
                return true;
            }
        }

        return false;

    }
};