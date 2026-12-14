#include <vector>
#include <algorithm>
using namespace std;

class Solution {
private:
    int countDirectional(const vector<vector<int>>& grid, int dir) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        // dp[r][c] = height of the largest pyramid with apex at (r, c) (0 if grid[r][c] == 0, 1 if single cell)
        vector<vector<int>> dp = grid;
        int total = 0;

        int startRow = (dir == 1) ? m - 1 : 0;
        int endRow = (dir == 1) ? -1 : m;

        for (int r = startRow; r != endRow; r -= dir) {
            int nr = r + dir;
            if (nr < 0 || nr >= m) {
                continue;
            }
            for (int c = 1; c < n - 1; ++c) {
                if (dp[r][c] == 1) {
                    dp[r][c] = 1 + min({dp[nr][c - 1], dp[nr][c], dp[nr][c + 1]});
                    total += dp[r][c] - 1;
                }
            }
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }
        return countDirectional(grid, 1) + countDirectional(grid, -1);
    }
};
