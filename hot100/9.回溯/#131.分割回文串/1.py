"""
给你一个字符串 s，请你将 s 分割成一些子串，使每个子串都是回文串。返回 s 所有可能的分割方案。

示例 1
输入：s = "aab"
输出：[["a", "a", "b"], ["aa", "b"]]

示例 2
输入：s = "a"
输出：[["a"]]
"""


class Solution:
    def _check(self, s):
        left, right = 0, len(s) - 1
        
        while left<=right:
            if s[left] != s[right]:
                return False

            left += 1
            right -= 1
        
        return True

        
    def partition(self, s: str) -> list[list[str]]:
        ans, res = [], []
        n = len(s)
        
        def dfs(start):
            if start == n:
                ans.append(res[:])
                return
            
            for end in range(start, n):  # length 是当前要分割的子串的长度
                sub = s[start:end+1]
                
                if not self._check(sub): # 检查当前子串，如果不是回文直接剪枝
                    continue
                
                res.append(sub)
                dfs(end+1)
                res.pop()
            
            return
        
        dfs(0)
        
        return ans
        
                
            