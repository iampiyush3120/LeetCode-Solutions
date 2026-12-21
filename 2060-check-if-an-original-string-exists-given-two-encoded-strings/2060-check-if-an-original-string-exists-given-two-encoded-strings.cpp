class Solution {
    // Memoization table: dp[i][j][diff + 1000]
    // 0 = unvisited, 1 = false, 2 = true
    int dp[41][41][2005];

    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        int n1 = s1.size(), n2 = s2.size();
        
        // Base case: both strings fully traversed
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        
        // Return cached result if already computed
        if (dp[i][j][diff + 1000] != 0) {
            return dp[i][j][diff + 1000] == 2;
        }

        bool res = false;

        // 1. Parse consecutive digits in s1 as a wildcard count (up to 3 digits)
        if (i < n1 && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < n1 && k < i + 3 && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + val, s1, s2)) {
                    res = true;
                    break;
                }
            }
        }
        // 2. Parse consecutive digits in s2 as a wildcard count (up to 3 digits)
        else if (j < n2 && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < n2 && k < j + 3 && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - val, s1, s2)) {
                    res = true;
                    break;
                }
            }
        }
        // 3. No digits at current pointers; resolve based on wildcard balance (diff)
        else {
            if (diff > 0) {
                // s1 has extra wildcards; consume 1 to match a literal character in s2
                if (j < n2 && dfs(i, j + 1, diff - 1, s1, s2)) {
                    res = true;
                }
            } else if (diff < 0) {
                // s2 has extra wildcards; consume 1 to match a literal character in s1
                if (i < n1 && dfs(i + 1, j, diff + 1, s1, s2)) {
                    res = true;
                }
            } else {
                // diff == 0: both current characters must match literally
                if (i < n1 && j < n2 && s1[i] == s2[j] && dfs(i + 1, j + 1, 0, s1, s2)) {
                    res = true;
                }
            }
        }

        dp[i][j][diff + 1000] = res ? 2 : 1;
        return res;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        // Initialize DP table to 0 (unvisited)
        for (int i = 0; i <= s1.size(); ++i) {
            for (int j = 0; j <= s2.size(); ++j) {
                for (int d = 0; d < 2005; ++d) {
                    dp[i][j][d] = 0;
                }
            }
        }
        return dfs(0, 0, 0, s1, s2);
    }
};