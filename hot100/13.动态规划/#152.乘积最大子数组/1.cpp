/*
给你一个整数数组 nums ，请你找出数组中乘积最大的非空连续子数组（该子数组中至少包含一个数字），并返回该子数组所对应的乘积。

测试用例的答案是一个 32-位 整数。

示例 1:
输入: nums = [2,3,-2,4]
输出: 6

示例 2:
输入: nums = [-2,0,-1]
输出: 0
*/

#include <vector>

class Solution {
public:
    int maxProduct(std::vector<int>& nums) {
        const int n = nums.size();

        // 1. 初始化前缀/后缀积 prod 为 1，最终答案最大值 ans
        int prod = 1;
        int ans = nums[0];

        // 从前往后扫一遍数组，计算当前元素和前缀积之前的乘积大小，并更新前缀积
        for (int i = 0; i < n; ++i) {
            ans = std::max(ans, nums[i] * prod);

            prod = nums[i] != 0 ? nums[i] * prod : 1;
        }

        // 从后往前扫一遍，数组，计算后缀积之间的大小关系
        for (int i = n - 1; i >= 0; --i) {
            ans = std::max(ans, nums[i] * prod);

            prod = nums[i] != 0 ? nums[i] * prod : 1;
        }
        
        return ans;
    }
};
