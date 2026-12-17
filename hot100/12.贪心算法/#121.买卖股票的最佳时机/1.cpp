/*
给定一个数组 prices ，它的第 i 个元素 prices[i] 表示一支给定股票第 i 天的价格。

你只能选择 某一天 买入这只股票，并选择在 未来的某一个不同的日子 卖出该股票。设计一个算法来计算你所能获取的最大利润。

返回你可以从这笔交易中获取的最大利润。如果你不能获取任何利润，返回 0 。

示例 1：
输入：[7,1,5,3,6,4]
输出：5

示例 2：
输入：prices = [7,6,4,3,1]
输出：0
*/

#include <vector>

/*
1.计算当前日期 i 卖出所能得到的利润，这一天卖出能让利润最大要求在前 0 - i-1 里面价格最小的时候买入
2.当今天日期 i 过了以后呢，就看看今天 i 会不会成为过去的日期里面最小的价格
3.对于第 0 天的最小买入就是当前自己的价格
*/


class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        int min_price = prices[0];
        int max_profit = 0;
        int n = prices.size();

        for (int i = 0; i < n; i++){
            int profit = prices[i] - min_price; // 今天所能卖出的最大利润
            max_profit = std::max(max_profit, profit);
            min_price = std::min(min_price, prices[i]);
        }

        return max_profit;
    }
};
