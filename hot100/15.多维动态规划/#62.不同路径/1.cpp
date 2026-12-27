/*
一个机器人位于一个 m x n 网格的左上角 （起始点在下图中标记为 “Start” ）。

机器人每次只能向下或者向右移动一步。机器人试图达到网格的右下角（在下图中标记为 “Finish” ）。

问总共有多少条不同的路径？

示例 1：
输入：m = 3, n = 7
输出：28

示例 2：
输入：m = 3, n = 2
输出：3
*/

# include<vector>

class Solution {
public:
    int uniquePaths(int m, int n) {
        // 建立一个二维的路径状态表dp，每个坐标保存着到该坐标有多少条路径
        std::vector<std::vector<int>> dp (m, std::vector<int>(n, 0));
        dp[0][0] = 1;
        const int DIRS[2][2] = {{-1, 0}, {0, -1}};

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                for (const auto& [dr, dc] : DIRS) {
                    int pr = r + dr, pc = c + dc;
                    if (pr >= 0 && pr < m && pc >= 0 && pc < n) {
                        dp[r][c] += dp[pr][pc];
                    }
                }
            }
        }

        return dp[m - 1][n - 1];
    }
};
