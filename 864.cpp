#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int minTime(vector<int>& times) {
        int n = static_cast<int>(times.size());
        if (n == 1) return times[0];

        sort(times.begin(), times.end());
        if (n == 2) return times[1];

        int total = 0;
        int i = n - 1;

        while (i >= 3) {
            int strategyA = times[i] + 2 * times[0] + times[i - 1];
            int strategyB = times[1] + times[0] + times[i] + times[1];
            total += min(strategyA, strategyB);
            i -= 2;
        }

        if (i == 2) {
            total += times[2] + times[0] + times[1];
        } else if (i == 1) {
            total += times[1];
        }

        return total;
    }
};
