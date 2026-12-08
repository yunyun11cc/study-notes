"""
给定一个 m x n 二维字符网格 board 和一个字符串单词 word。如果 word 存在于网格中，返回 True；否则，返回 False。
单词必须按照字母顺序，通过相邻的单元格内的字母构成，其中“相邻”单元格是那些水平相邻或垂直相邻的单元格。同一个单元格内的字母不允许被重复使用。

示例 1
输入：board = [["A", "B", "C", "E"], ["S", "F", "C", "S"], ["A", "D", "E", "E"]], word = "ABCCED"
输出：True

示例 2
输入：board = [["A", "B", "C", "E"], ["S", "F", "C", "S"], ["A", "D", "E", "E"]], word = "SEE"
输出：True

示例 3
输入：board = [["A", "B", "C", "E"], ["S", "F", "C", "S"], ["A", "D", "E", "E"]], word = "ABCB"
输出：False
"""


class Solution:
    def exist(self, board: list[list[str]], word: str) -> bool:
        m = len(board)
        n = len(board[0])
        start = []
        DIRS = ((-1, 0), (1, 0), (0, -1), (0, 1))
        
        for r in range(m):
            for c in range(n):
                if board[r][c] == word[0]:
                    start.append((r, c)) # 找到要遍历的起点
        
        if len(start) == 0: # 没有起点
            return False
        
        def dfs(i, r, c):
            if not (0<=r<m and 0<=c<n) or board[r][c] == '#':
                return False # 返回上一层
            
            if board[r][c] != word[i]: # 字符不匹配直接返回 False
                return False
            
            if i == len(word)-1: # 最后一个字符匹配返回 True
                return True
            
            board[r][c] = '#'
            for dr, dc in DIRS:  # 递归四个领居，
                nr, nc = r+dr, c+dc
                if dfs(i+1, nr, nc): 
                    return True
            board[r][c] = word[i]
            
            return False
            
        
        for r, c in start:
            if dfs(0, r, c):
                return True
            
        return False