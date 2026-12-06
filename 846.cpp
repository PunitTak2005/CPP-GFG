#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDeg, inDeg;

        adj.reserve(pairs.size() * 2);
        outDeg.reserve(pairs.size() * 2);
        inDeg.reserve(pairs.size() * 2);

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int startNode = pairs[0][0];
        for (const auto& [node, deg] : outDeg) {
            if (deg - inDeg[node] == 1) {
                startNode = node;
                break;
            }
        }

        vector<vector<int>> ans;
        ans.reserve(pairs.size());

        auto dfs = [&](auto& self, int u) -> void {
            auto& neighbors = adj[u];
            while (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                self(self, v);
                ans.push_back({u, v});
            }
        };

        dfs(dfs, startNode);
        reverse(ans.begin(), ans.end());
        return ans;
    }
};
