"""
给你一个无重复元素的整数数组 candidates 和一个目标整数 target，找出 candidates 中可以使数字和为目标数 target 的所有不同组合，并以列表形式返回。
candidates 中的同一个数字可以无限制重复被选取。如果至少一个数字的被选数量不同，则两种组合是不同的。

示例 1
输入：candidates = [2, 3, 6, 7], target = 7
输出：[[2, 2, 3], [7]]

示例 2
输入：candidates = [2, 3, 5], target = 8
输出：[[2, 2, 2, 2], [2, 3, 3], [3, 5]]

示例 3
输入：candidates = [2], target = 1
输出：[]
"""


class Solution:
    def combinationSum(self, candidates: list[int], target: int) -> list[list[int]]:
        ans, res = [], []
        
        def dfs(start, sum):
            if sum == target:
                ans.append(res[:])
                return
            
            if sum > target:
                return
            
            for i in range(start, len(candidates)):
                sum += candidates[i]
                res.append(candidates[i])
                    
                dfs(i, sum)
                sum -= candidates[i]
                res.pop()

            return
        
        dfs(0, 0)
        
        return ans
