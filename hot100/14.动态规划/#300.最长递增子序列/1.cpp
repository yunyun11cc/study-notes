/*
给你一个整数数组 nums ，找到其中最长严格递增子序列的长度。

子序列 是由数组派生而来的序列，删除（或不删除）数组中的元素而不改变其余元素的顺序。例如，[3,6,2,7] 是数组 [0,3,1,6,2,2,7] 的子序列。

示例 1：
输入：nums = [10,9,2,5,3,7,101,18]
输出：4

示例 2：
输入：nums = [0,1,0,3,2,3]
输出：4

示例 3：
输入：nums = [7,7,7,7,7,7,7]
输出：1
*/

#include <vector>

class Solution {
public:
    int lengthOfLIS(std::vector<int>& nums) {
        // 初始化状态数组dp，所有的状态初始化为 1，因为所有的元素自己就是一个严格递增的序列。
        // 用一个 max_length 来接住该子序列的最大长度并实时更新
        const int n = nums.size();
        std::vector<int> dp (n, 1);
        int max_length = 1; // 初始值为 1，假设最大长度就为1，那么最后更新完max_length还是1

        for (int i = 0; i < n; ++i) {
            int prefix_length = 0;
            for (int j = 0; j < i; ++j) {
                if (nums[j] < nums[i]) {
                    prefix_length = std::max(prefix_length, dp[j]);
                }
            }
            dp[i] = dp[i] + prefix_length;
            max_length = std::max(max_length, dp[i]);
        }

        return max_length;
    }
};
