#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class DSU {
public:
    vector<int> parent, rank;

    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) swap(ra, rb);
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) ++rank[ra];
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        // Map component root -> indices in that component (naturally in ascending order)
        unordered_map<int, vector<int>> compIndices;
        compIndices.reserve(n);
        for (int i = 0; i < n; ++i) {
            compIndices[dsu.find(i)].push_back(i);
        }

        string ans(n, ' ');
        for (auto& [root, idxs] : compIndices) {
            string chars;
            chars.reserve(idxs.size());
            for (int idx : idxs) {
                chars.push_back(s[idx]);
            }
            sort(chars.begin(), chars.end());

            for (size_t k = 0; k < idxs.size(); ++k) {
                ans[idxs[k]] = chars[k];
            }
        }

        return ans;
    }
};