class Solution {
private:
    bool dfs(int node, int parent, const vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;

        for (int nxt : adj[node]) {
            if (!visited[nxt]) {
                if (dfs(nxt, node, adj, visited)) {
                    return true;
                }
            } else if (nxt != parent) {
                // Visited neighbor that isn't the immediate parent -> cycle found
                return true;
            }
        }
        return false;
    }

public:
    bool isCycle(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<bool> visited(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                if (dfs(i, -1, adj, visited)) {
                    return true;
                }
            }
        }
        return false;
    }
};
