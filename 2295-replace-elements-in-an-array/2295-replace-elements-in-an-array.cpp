class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> numToIndex;
        
        // Map each distinct number to its initial index
        for (int i = 0; i < nums.size(); ++i) {
            numToIndex[nums[i]] = i;
        }
        
        // Process each replacement in O(1) average time
        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            
            int idx = numToIndex[oldVal];
            nums[idx] = newVal;
            
            // Update the map for subsequent operations
            numToIndex.erase(oldVal);
            numToIndex[newVal] = idx;
        }
        
        return nums;
    }
};