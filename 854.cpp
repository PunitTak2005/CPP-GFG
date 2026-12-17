class Solution {
  public:
    bool isTree(int V, vector<vector<int>> &edges) {
        // A tree with V vertices must have exactly V - 1 edges
        if (static_cast<int>(edges.size()) != V - 1) {
            return false;
        }

        vector<vector<int>> adj(V);
        for (const auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> visited(V, false);
        queue<int> q;
        q.push(0);
        visited[0] = true;
        int visitedCount = 1;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    visitedCount++;
                    q.push(neighbor);
                }
            }
        }

        return visitedCount == V;
    }
};
