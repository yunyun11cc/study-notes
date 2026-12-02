"""
给定一个不含重复数字的数组 nums，返回其所有可能的全排列。你可以按任意顺序返回答案。

示例 1
输入：nums = [1, 2, 3]
输出：[[1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1]]

示例 2
输入：nums = [0, 1]
输出：[[0, 1], [1, 0]]

示例 3
输入：nums = [1]
输出：[[1]]
"""


class Solution:
    def permute(self, nums: list[int]) -> list[list[int]]:
        ans, res = [], []
        n = len(nums)
        visited = set()
        
        def dfs():
            if len(visited) == n:
                ans.append(res[:])
                return
            
            for x in nums:
                if x not in visited:
                    res.append(x)
                    visited.add(x)
                    dfs()
                    visited.remove(x)
                    res.pop()
            
            return
            
        dfs()
        
        return ans
