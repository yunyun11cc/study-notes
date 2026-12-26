/*
给你一个 只包含正整数 的 非空 数组 nums 。请你判断是否可以将这个数组分割成两个子集，使得两个子集的元素和相等。

示例 1：
输入：nums = [1,5,11,5]
输出：true

示例 2：
输入：nums = [1,2,3,5]
输出：false
*/

#include <vector>

class Solution {
public:
    bool canPartition(std::vector<int>& nums) {
        // 1、先计算一遍nums的总和sum，如果和为奇数，那么可以直接剪枝返回false
        // 算出sum以后，将target = sum/2 置为我们的目标
        const int n = nums.size();
        int sum = 0;

        for (int i = 0; i < n; ++i) {
            sum += nums[i];
        }

        if (sum & 1) return false; // 提前剪枝，只有偶数和的数组才能分割
        int target = sum / 2;

        // 2、dp[j] 表示目前能否凑出和 j（连续数组代替两个 unordered_set）
        std::vector<char> dp(target + 1, 0);
        dp[0] = 1;

        for (int i = 0; i < n; ++i) {
            int num = nums[i];
            if (num > target) return false; // 单个元素超过一半，放哪边都会超标

            // 必须倒着遍历，防止同一轮刚更新的 dp[j - num] 被当前 num 重复使用
            for (int j = target; j >= num; --j) {
                if (dp[j - num]) dp[j] = 1;
            }

            if (dp[target]) return true;
        }

        return false;
    }
};
