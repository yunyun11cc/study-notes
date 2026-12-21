/*
给你一个整数数组 coins ，表示不同面额的硬币；以及一个整数 amount ，表示总金额。

计算并返回可以凑成总金额所需的 最少的硬币个数 。如果没有任何一种硬币组合能组成总金额，返回 -1 。

你可以认为每种硬币的数量是无限的。

示例 1：
输入：coins = [1, 2, 5], amount = 11
输出：3

示例 2：
输入：coins = [2], amount = 3
输出：-1

示例 3：
输入：coins = [1], amount = 0
输出：0
*/

#include <vector>

class Solution {
public:
    int coinChange(std::vector<int>& coins, int amount) {
        //1.coins 是我们的步长集合，先把 coins 排序，从最小步长开始选。并且初始化 dp 状态数组，初始化成 amount+1 绝不可能走出的步数
        // sort(coins.begin(), coins.end());
        std::vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;

        //2.遍历所有的步数 1-amount，往前枚举所有的 step更新 dp 里面的最小步数
        for (int i = 1; i <= amount; ++i) {
            for (const auto& step : coins) {
                if (step > i) continue;

                dp[i] = std::min(dp[i], dp[i-step] + 1);
            }
        }

        //3.返回最后的结果 dp[amount],如果小于 amount+1 正常返回，否则返回-1
        return dp[amount] != amount + 1 ? dp[amount] : -1;
    }
};
