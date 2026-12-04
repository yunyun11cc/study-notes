"""
给你一个整数数组 nums，数组中的元素互不相同。返回该数组所有可能的子集（幂集）。
解集不能包含重复的子集，你可以按任意顺序返回解集。

示例 1
输入：nums = [1, 2, 3]
输出：[[], [1], [2], [1, 2], [3], [1, 3], [2, 3], [1, 2, 3]]

示例 2
输入：nums = [0]
输出：[[], [0]]
"""


class Solution:
    def subsets(self, nums: list[int]) -> list[list[int]]:
        ans, res = [[]], []
        n = len(nums)
        
        def dfs(j):
            for i in range(j, n):
                res.append(nums[i])
                ans.append(res[:])
                dfs(i+1)
                res.pop()

            return
        
        dfs(0)
                
        return ans
