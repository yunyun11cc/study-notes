/*
你是一个专业的小偷，计划偷窃沿街的房屋。每间房内都藏有一定的现金，影响你偷窃的唯一制约因素就是相邻的房屋装有相互连通的防盗系统，如果两间相邻的房屋在同一晚上被小偷闯入，系统会自动报警。

给定一个代表每个房屋存放金额的非负整数数组，计算你 不触动警报装置的情况下 ，一夜之内能够偷窃到的最高金额。

示例 1：
输入：[1,2,3,1]
输出：4

示例 2：
输入：[2,7,9,3,1]
输出：12
*/

#include <vector>

/*
1.走到 i 的时候将 i 的金额和[0， i-2]区间内的最大金额合并并更新全局最大金额
2.要维护[0， i-2]内偷到的金额的最大值，必须在 i 计算完后再将 i-1 并入区间然后更新
*/


class Solution {
public:
    int rob(std::vector<int>& nums) {
        int n = nums.size();
        int prefix_rob = 0; // 每个 i-1 可以偷到的最大金额
        int prefix_max = 0; // 区间内可偷的最大金额
        int max_total = 0; // 维护的全局最大值
        
        for (int i = 0; i < n; ++i) {
            // 看当前这一家可以偷到的最大金额，并更新全局最大值
            int curr_rob = nums[i] + prefix_max;
            max_total = std::max(max_total, curr_rob);

            // 将 i-1 加入区间 [0, i-2]中为下一个 i 服务
            prefix_max = std::max(prefix_max, prefix_rob);
            
            // 将当前的最大值更新成 i-1 的最大值
            prefix_rob = curr_rob;
        }

        return max_total;
    }
};
