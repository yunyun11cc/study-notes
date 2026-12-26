/*
给你一个整数 n ，返回 和为 n 的完全平方数的最少数量 。

完全平方数 是一个整数，其值等于另一个整数的平方；换句话说，其值等于一个整数自乘的积。例如，1、4、9 和 16 都是完全平方数，而 3 和 11 不是。

示例 1：
输入：n = 12
输出：3

示例 2：
输入：n = 13
输出：2
*/


#include <vector>
#include <climits>


class Solution {
public:
    int numSquares(int n) {
        // 1. 准备不超过 n 的平方数步长集合，并初始化 dp 数组（0 号台阶为 0，其余待求台阶设足够大的初值）
        std::vector<int> Squares; // 平方数步长集合
        for (int i = 1; i * i <= n; ++i) {
            Squares.push_back(i * i);
        }

        std::vector<int> dp(n+1, INT_MAX); // 每一个台阶的最小步数状态
        dp[0] = 0;

        // 2. 从 1 到 n 逐阶遍历，枚举不超过当前阶数 i 的步长 step，比较各前驱台阶步数 + 1，更新第 i 阶的最少步数
        for (int i = 1; i <= n; ++i) {
            for (const auto& step : Squares) {
                if (step > i) break; // 只枚举不超过当前阶数 i 的步长
                
                dp[i] = std::min(dp[i-step]+1, dp[i]);
            }
        }
        
        
        // 3. 返回第 n 阶记录的最少步数
        return dp[n];
    }
};
