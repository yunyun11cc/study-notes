/*
给你一个非负整数数组 nums ，你最初位于数组的 第一个下标 。数组中的每个元素代表你在该位置可以跳跃的最大长度。

判断你是否能够到达最后一个下标，如果可以，返回 true ；否则，返回 false 。

示例 1：
输入：nums = [2,3,1,1,4]
输出：true

示例 2：
输入：nums = [3,2,1,0,4]
输出：false
*/

#include <vector>

/*
1.到达每个节点准备出发之前先做判断，自己的位置加上自己的最大步长能够达到或者跨过终点，如果可以的话直接返回 true
2.如果不行才去下一个区间里面找最优落点，然后再回到上面做判断
3.如果这个区间里面有多个最优解，只选其中一个验证，如果最优解的下一步落点仍在这个区间里面，那就返回 false
*/


class Solution {
public:
    bool canJump(std::vector<int>& nums) {
        int n = nums.size();
        int i = 0; //初始的位置为 0，i 作为我们每一次跳跃后的坐标

        while (i < n-1){
            if (i + nums[i] >= n-1){
                return true;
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
            if (_max <= k){
                return false;
            }
        }

        return true;
    }
};
