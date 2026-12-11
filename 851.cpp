#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) {
            return false;
        }

        // pref[i]: earliest index in t where s[0..i] can be matched (m if impossible)
        vector<int> pref(n, m);
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j == m) {
                break;
            }
            pref[i] = j;
            ++j;
        }

        // If the entire string s matched in order, no replacement is needed
        if (pref[n - 1] < m) {
            return true;
        }

        // suff[i]: latest index in t where s[i..n-1] can start matching (-1 if impossible)
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j < 0) {
                break;
            }
            suff[i] = j;
            --j;
        }

        // Try replacing s[i] and verify at least one character in t sits between leftEnd and rightStart
        for (int i = 0; i < n; ++i) {
            int leftEnd = (i == 0) ? -1 : pref[i - 1];
            int rightStart = (i + 1 == n) ? m : suff[i + 1];

            if (leftEnd < m && rightStart >= 0 && rightStart - leftEnd >= 2) {
                return true;
            }
        }

        return false;
    }
};
