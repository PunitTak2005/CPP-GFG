#include <vector>
#include <deque>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = static_cast<int>(arr.size());
        long long K = k;

        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + arr[i];
        }

        auto canAchieveLength = [&](int len) -> bool {
            if (len <= 1) return true;
            deque<int> dq; // indices of elements in decreasing order of value
            for (int i = 0; i < n; ++i) {
                while (!dq.empty() && dq.front() <= i - len) {
                    dq.pop_front();
                }
                while (!dq.empty() && arr[dq.back()] <= arr[i]) {
                    dq.pop_back();
                }
                dq.push_back(i);

                if (i >= len - 1) {
                    int l = i - len + 1;
                    long long maxVal = arr[dq.front()];
                    long long sumVal = pref[i + 1] - pref[l];
                    long long cost = 1LL * len * maxVal - sumVal;
                    if (cost <= K) return true;
                }
            }
            return false;
        };

        int low = 1, high = n, ans = 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (canAchieveLength(mid)) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return ans;
    }
};
