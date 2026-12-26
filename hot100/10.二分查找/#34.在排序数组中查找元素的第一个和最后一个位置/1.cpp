/*
给你一个按照非递减顺序排列的整数数组 nums，和一个目标值 target。请你找出给定目标值在数组中的开始位置和结束位置。

如果数组中不存在目标值 target，返回 [-1, -1]。

你必须设计并实现时间复杂度为 O(log n) 的算法解决此问题。

示例 1：
输入：nums = [5,7,7,8,8,10], target = 8
输出：[3,4]

示例 2：
输入：nums = [5,7,7,8,8,10], target = 6
输出：[-1,-1]

示例 3：
输入：nums = [], target = 0
输出：[-1,-1]
*/

#include <vector>

class Solution {
public:
    std::vector<int> searchRange(std::vector<int>& nums, int target) {
        // 在数组中利用二分找我们的target，将终点和起点的位置初始化成 -1
        // 每次命中target的时候就把位置更新，直到二分的条件失败
        std::vector<int> range(2, -1);
        const int n = nums.size();
        int left = 0, right = n - 1;
        
        // 第一趟先尝试在左边找到起点
        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (target == nums[mid]) {
                range[0] = mid;
                right = mid - 1;
            }

            else if (target < nums[mid]) right = mid - 1;

            else left = mid + 1;
        }

        left = 0, right = n - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (target == nums[mid]) {
                range[1] = mid;
                left = mid + 1;
            }

            else if (target < nums[mid]) right = mid - 1;

            else left = mid + 1;
        }

        return range;
    }
};