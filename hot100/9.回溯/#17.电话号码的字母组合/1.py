"""
给定一个仅包含数字 2-9 的字符串 digits，返回所有它能表示的字母组合。答案可以按任意顺序返回。
数字到字母的映射与电话按键相同（2: abc, 3: def, 4: ghi, 5: jkl, 6: mno, 7: pqrs, 8: tuv, 9: wxyz）。

示例 1
输入：digits = "23"
输出：["ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"]

示例 2
输入：digits = ""
输出：[]

示例 3
输入：digits = "2"
输出：["a", "b", "c"]
"""


class Solution:
    def letterCombinations(self, digits: str) -> list[str]:
        letter_map = {'2': "abc", '3': "def",
                      '4': "ghi", '5': "jkl",
                      '6': "mno", '7': "pqrs",
                      '8': "tuv", '9': "wxyz"} # 字符映射表
        ans, path = [], []
        n = len(digits)
        
        def dfs(i):
            if len(path) == n:
                letter = "".join(path)
                ans.append(letter)
                return
            
            # 在 digits 中拿到对应的数字
            curr_letter = letter_map[digits[i]]
            for ch in curr_letter:
                path.append(ch)
                dfs(i+1)
                path.pop()
            
            return
                    
        dfs(0)
        
        return ans
                    
            
        
