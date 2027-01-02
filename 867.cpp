class Solution {
  public:
    long long countAtMost(const vector<int>& arr, int bound) {
        if (bound < 0) return 0;
        long long total = 0;
        long long currentLen = 0;
        for (int x : arr) {
            if (x <= bound) {
                currentLen++;
                total += currentLen;
            } else {
                currentLen = 0;
            }
        }
        return total;
    }

    int countSubarrays(vector<int>& arr, int l, int r) {
        return static_cast<int>(countAtMost(arr, r) - countAtMost(arr, l - 1));
    }
};
