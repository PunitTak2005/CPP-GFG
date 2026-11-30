class Solution {
  private:
    static constexpr int MOD = 1e9 + 7;

    int dfs(int curr, int dest, vector<vector<int>>& adj, vector<int>& dp) {
        if (curr == dest) {
            return 1;
        }
        if (dp[curr] != -1) {
            return dp[curr];
        }

        long long paths = 0;
        for (int nxt : adj[curr]) {
            paths = (paths + dfs(nxt, dest, adj, dp)) % MOD;
        }

        return dp[curr] = static_cast<int>(paths);
    }

  public:
    int countPaths(vector<vector<int>>& adj, int u, int v) {
        int n = static_cast<int>(adj.size());
        vector<int> dp(n, -1);
        return dfs(u, v, adj, dp);
    }
};
