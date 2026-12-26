/*
给定一个长度为 n 的 0 索引整数数组 nums。初始位置为 nums[0]。

每个元素 nums[i] 表示从索引 i 向后跳转的最大长度。换句话说，如果你在索引 i 处，你可以跳转到任意 (i + j) 处：
- 0 <= j <= nums[i] 且
- i + j < n

返回到达 nums[n - 1] 的最小跳跃次数。生成的测试用例可以到达 nums[n - 1]。

示例 1：
输入：nums = [2,3,1,1,4]
输出：2

示例 2：
输入：nums = [2,3,0,1,4]
输出：2
*/

#include <vector>

class Solution {
public:
    int jump(std::vector<int>& nums) {
        int n = nums.size();
        int i = 0; //初始的位置为 0，i 作为我们每一次跳跃后的坐标
        int count = 0; //最后走的总步数

        while (i < n-1){
            if (i + nums[i] >= n-1){
                return count+1;
            }

            //在区间[i+1，i+nums[i]]里面找到最优的路径，找到 i+nums[i]最大的坐标
            int _max = 0; //该路径最远可跳到的落点坐标
            int j = i + 1; // 区间的起点
            int k = i + nums[i];//区间的终点
            while(j <= k){
                if (j + nums[j] > _max){
                    _max = j + nums[j];
                    i = j;
                }
                j++;
            }
            count++;//找到下一个坐标 i 以后跳跃次数加 1
        }

        return count;
    }
};
