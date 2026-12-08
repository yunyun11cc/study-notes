"""
数字 n 代表生成括号的对数，请你设计一个函数，用于能够生成所有可能的并且有效的括号组合。

示例 1
输入：n = 3
输出：["((()))", "(()())", "(())()", "()(())", "()()()"]

示例 2
输入：n = 1
输出：["()"]
"""


class Solution:
    def generateParenthesis(self, n: int) -> list[str]:
        ans, res = [], []
        
        def dfs(left, right):
            if left == n:
                tmp = res[:]
                for _ in range(n - right):
                    tmp.append(')')
                ans.append("".join(tmp))
                return
            
            if left < n:
                res.append('(')
                dfs(left+1, right)
                res.pop()
            
            if right < left:
                res.append(')')
                dfs(left, right+1)
                res.pop()
            
            return
        
        dfs(0, 0)

        return ans
