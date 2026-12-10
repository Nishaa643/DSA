class Solution {
public:

    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> valToIdx;
        valToIdx.reserve(nums.size());

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            valToIdx[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = valToIdx[oldVal];
            nums[idx] = newVal;

            valToIdx.erase(oldVal);
            valToIdx[newVal] = idx;
        }

        return nums;
    }
};