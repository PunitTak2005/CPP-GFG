#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = (int)arr.size();
        if (n == 0) return 0;

        // Pair each value with its original index to get sorted ranks.
        vector<pair<int, int>> vals(n);
        for (int i = 0; i < n; ++i) {
            vals[i] = {arr[i], i};
        }
        sort(vals.begin(), vals.end());

        // Map original index -> sorted rank (0 .. n-1)
        vector<int> pos_of_rank(n);
        for (int r = 0; r < n; ++r) {
            pos_of_rank[vals[r].second] = r;
        }

        // Each deque in the final sorted concatenation is a contiguous range
        // of sorted ranks [L, R] that can be formed by valid front/back pushes.
        // Greedy DP over sorted ranks: partition ranks into minimum valid deques.
        vector<int> dp(n + 1, 1e9);
        dp[0] = 0;

        for (int r = 0; r < n; ++r) {
            int cur_min_pos = arr.size();
            int cur_max_pos = -1;
            // Check validity of rank subarray [L .. r]
            // A subarray of sorted values is valid for one deque if its
            // indices in arr[] form a unimodal/bitonic-pushable sequence
            // (every element is either < current min or > current max of the deque).
            vector<int> idxs;
            for (int L = r; L >= 0; --L) {
                idxs.push_back(vals[L].second);
                // Sort indices to simulate left-to-right arrival order
                vector<int> order = idxs;
                sort(order.begin(), order.end());

                int lo = arr[order[0]], hi = arr[order[0]];
                bool ok = true;
                for (int k = 1; k < (int)order.size(); ++k) {
                    int v = arr[order[k]];
                    if (v < lo) lo = v;
                    else if (v > hi) hi = v;
                    else { ok = false; break; }
                }
                if (!ok) break;
                if (dp[L] != (int)1e9) {
                    dp[r + 1] = min(dp[r + 1], dp[L] + 1);
                }
            }
        }

        return dp[n];
    }
};
