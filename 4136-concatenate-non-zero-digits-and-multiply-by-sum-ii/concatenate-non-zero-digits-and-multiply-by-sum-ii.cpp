class Solution {
public:
    vector<int> sumAndMultiply(string s, vector<vector<int>>& queries) {

        constexpr long long MOD = 1000000007LL;
        int m = static_cast<int>(s.size());

        vector<int> nz;
        vector<int> pos;
        nz.reserve(m);
        pos.reserve(m);

        for (int i = 0; i < m; ++i) {
            if (s[i] != '0') {
                nz.push_back(s[i] - '0');
                pos.push_back(i);
            }
        }

        int k = static_cast<int>(nz.size());
        vector<long long> prefSum(k + 1, 0);
        vector<long long> prefNum(k + 1, 0);
        vector<long long> pow10(k + 1, 1);

        for (int i = 0; i < k; ++i) {
            prefSum[i + 1] = prefSum[i] + nz[i];
            prefNum[i + 1] = (prefNum[i] * 10 + nz[i]) % MOD;
            pow10[i + 1] = (pow10[i] * 10) % MOD;
        }

        vector<int> ans;
        ans.reserve(queries.size());

        for (const auto& q : queries) {
            int l = q[0];
            int r = q[1];

            int L = static_cast<int>(lower_bound(pos.begin(), pos.end(), l) - pos.begin());
            int R = static_cast<int>(upper_bound(pos.begin(), pos.end(), r) - pos.begin()) - 1;

            if (L > R) {
                ans.push_back(0);
                continue;
            }

            int cnt = R - L + 1;
            long long digitSum = (prefSum[R + 1] - prefSum[L]) % MOD;
            long long x = (prefNum[R + 1] - (prefNum[L] * pow10[cnt]) % MOD + MOD) % MOD;
            long long val = (x * digitSum) % MOD;
            ans.push_back(static_cast<int>(val));
        }

        return ans;

    }
};