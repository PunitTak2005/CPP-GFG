#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    int subarrayRanges(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        long long sumMax = 0;
        long long sumMin = 0;

        stack<int> st;

        // 1. Contribution as subarray maximum
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || arr[st.top()] <= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMax += static_cast<long long>(arr[mid]) * count;
            }
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // 2. Contribution as subarray minimum
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || arr[st.top()] >= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMin += static_cast<long long>(arr[mid]) * count;
            }
            st.push(i);
        }

        return static_cast<int>(sumMax - sumMin);
    }
};
