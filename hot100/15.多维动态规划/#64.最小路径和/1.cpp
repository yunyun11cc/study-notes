/*
给定一个包含非负整数的 m x n 网格 grid ，请找出一条从左上角到右下角的路径，使得路径上的数字总和为最小。

说明：每次只能向下或者向右移动一步。

示例 1：
输入：grid = [[1,3,1],[1,5,1],[4,2,1]]
输出：7

示例 2：
输入：grid = [[1,2,3],[4,5,6]]
输出：12
*/

#include <vector>

class Solution {
public:
    int minPathSum(std::vector<std::vector<int>>& grid) {
        // 1、初始化状态表 dp，每个坐标的状态保存着走到当前位置的最小路径和
        const int m = grid.size(), n = grid[0].size();
        std::vector<std::vector<int>> dp (m, std::vector<int>(n, 0));
        dp[0][0] = grid[0][0]; // 起始点的初始状态更新成其权值

        const int DIRS[2][2] = {{-1, 0}, {0, -1}};

        // 2、遍历 grid 中所有的坐标，比较上和左边路径的状态大小，将更新的路径和加到自己的状态上
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                int prev = INT_MAX;
                for (const auto& [dr, dc] : DIRS) {
                    int pr = r + dr, pc = c + dc;
                    if (pr >= 0 && pr < m && pc >= 0 && pc < n) {
                        prev = std::min(prev, dp[pr][pc]);
                    }
                }
                
                if (prev == INT_MAX) prev = 0;
                dp[r][c] = grid[r][c] + prev;
            }
        }

        return dp[m - 1][n - 1];
    }
};
