class Solution {
public:
    int minScore(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int, int>>> adj(n + 1);
        for (const auto& road : roads) {
            int u = road[0];
            int v = road[1];
            int dist = road[2];
            adj[u].push_back({v, dist});
            adj[v].push_back({u, dist});
        }

        vector<bool> visited(n + 1, false);
        queue<int> q;
        visited[1] = true;
        q.push(1);

        int minScore = INT_MAX;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (const auto& [nxt, dist] : adj[curr]) {
                minScore = min(minScore, dist);
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    q.push(nxt);
                }
            }
        }

        return minScore;
    }
};