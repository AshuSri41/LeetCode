class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        // values are in [1, 1e6], so a flat array is faster than unordered_map
        static int pos[1000001];
        for (int i = 0; i < nums.size(); ++i)
            pos[nums[i]] = i;

        for (auto& op : operations) {
            int idx = pos[op[0]];
            nums[idx] = op[1];
            pos[op[1]] = idx;
        }
        return nums;
    }
};