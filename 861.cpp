class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long span = 1LL * r - l;
        if (n < 3 || span < 1 || n - 1 > 2 * span) {
            return {-1};
        }

        int peakIdx = max(1LL, (n - 1) - span);
        if (peakIdx > span) {
            return {-1};
        }

        vector<int> ans(n);
        ans[peakIdx] = r;

        for (int i = peakIdx - 1; i >= 0; --i) {
            ans[i] = ans[i + 1] - 1;
        }
        for (int i = peakIdx + 1; i < n; ++i) {
            ans[i] = ans[i - 1] - 1;
        }

        return ans;
    }
};
