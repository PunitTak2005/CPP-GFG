class Solution {
public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 1, 0);

        // Initialize BIT in O(n) where every slot starts as empty (1)
        for (int i = 1; i <= n; i++) {
            bit[i] += 1;
            int parent = i + (i & -i);
            if (parent <= n) {
                bit[parent] += bit[i];
            }
        }

        // Highest power of 2 <= n for binary lifting
        int maxPow = 1;
        while ((maxPow << 1) <= n) {
            maxPow <<= 1;
        }

        vector<int> ans(n, 0);
        int pos = 0; // 0-indexed among currently remaining empty slots

        for (int k = 1; k <= n; k++) {
            int rem = n - k + 1;
            pos = (pos + k) % rem;
            int target = pos + 1; // 1-indexed k-th empty slot to find

            // Binary lifting to find the smallest index with prefix sum >= target
            int idx = 0;
            for (int step = maxPow; step > 0; step >>= 1) {
                if (idx + step <= n && bit[idx + step] < target) {
                    idx += step;
                    target -= bit[idx];
                }
            }
            int slot = idx + 1;

            ans[slot - 1] = k;

            // Mark slot as used (-1)
            for (int i = slot; i <= n; i += (i & -i)) {
                bit[i] -= 1;
            }
        }

        return ans;
    }
};
