class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // 128 covers all standard ASCII characters (uppercase, lowercase, digits)
        bool canReplace[128][128] = {false};
        
        for (const auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }
        
        int n = s.length();
        int m = sub.length();
        
        // Try every valid starting index in s
        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                char orig = sub[j];
                char target = s[i + j];
                if (orig != target && !canReplace[orig][target]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                return true;
            }
        }
        
        return false;
    }
};