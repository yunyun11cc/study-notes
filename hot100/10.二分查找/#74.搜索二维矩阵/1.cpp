/*
给你一个满足下述两条属性的 m x n 整数矩阵：
- 每行中的整数从左到右按非严格递增顺序排列。
- 每行的第一个整数大于前一行的最后一个整数。

给你一个整数 target ，如果 target 在矩阵中，返回 true ；否则，返回 false 。

示例 1：
输入：matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 3
输出：true

示例 2：
输入：matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 13
输出：false
*/

#include <vector>

class Solution {
public:
    bool searchMatrix(std::vector<std::vector<int>>& matrix, int target) {
        // 先从矩阵最中心的元素开始按行搜索，利用二分先搜索完所在的行，再跳行搜索
        // 跳行去上半或者下半的矩阵中心
        const int m = matrix.size();
        const int n = matrix[0].size();

        int top = 0, bottom = m - 1; // 行指针，控制在不同行之间跳转
        int left = 0, right = n - 1; // 列指针，控制在行中搜索

        // 在一行里面搜索的时候我们先和头尾比较，确定target在这一行的范围里面，如果比头小就直接往上跳，比尾大就往下跳。
        int row = 0;

        while (top <= bottom) {
            row = top + (bottom - top) / 2;

            if (target < matrix[row][0]) bottom = row - 1;

            else if (target > matrix[row][n - 1]) top = row + 1;

            else break; // target 落在该行 [头, 尾] 内，锁定目标行
        }

        if (top > bottom) return false;

        while (left <= right) {
            int col = left + (right - left) / 2;

            if(target == matrix[row][col]) return true;

            else if (target > matrix[row][col]) left = col + 1;

            else if (target < matrix[row][col]) right = col - 1;
        }
        
        return false;
    }
};
