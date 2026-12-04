class Solution {
private:
    bool dfs(int u, vector<vector<int>>& adj, vector<bool>& visited, vector<bool>& recStack) {
        visited[u] = true;
        recStack[u] = true;

        for (int v : adj[u]) {
            if (!visited[v]) {
                if (dfs(v, adj, visited, recStack)) {
                    return true;
                }
            } else if (recStack[v]) {
                // Back edge to an ancestor currently on the recursion path
                return true;
            }
        }

        recStack[u] = false;
        return false;
    }

public:
    bool isCyclic(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<bool> visited(V, false);
        vector<bool> recStack(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                if (dfs(i, adj, visited, recStack)) {
                    return true;
                }
            }
        }

        return false;
    }
};
