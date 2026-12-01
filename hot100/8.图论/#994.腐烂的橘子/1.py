from collections import deque

"""
给定二维网格 grid，其中 0 表示空格，1 表示新鲜橘子，2 表示腐烂的橘子。
每过一分钟，在这一分钟开始时已腐烂的橘子会让上下左右相邻的新鲜橘子腐烂。
返回让所有新鲜橘子腐烂所需的最少分钟数。如果有橘子始终保持新鲜，返回 -1。

示例 1
输入：grid = [[2, 1, 1], [1, 1, 0], [0, 1, 1]]
输出：4

示例 2
输入：grid = [[2, 0, 1]]
输出：-1
解释：中间的空格隔开了两个橘子。

示例 3
输入：grid = [[0, 2]]
输出：0
解释：初始状态就没有新鲜橘子。
"""

# 1. 扫全图：所有 2 的坐标入队，同时数出新鲜橘子 fresh；队列非空时进 while，每轮先存 size = len(q)
# 2. 只弹 size 个：r, c 出队，四个方向 nr, nc 界内且为 1 → 立刻改 2 并入队（入队即标记），fresh -= 1
# 3. 这一批弹完后，队列非空 → minutes += 1；出 while 后 fresh > 0 返回 -1，否则返回 minutes


class Solution:
    def orangesRotting(self, grid: list[list[int]]) -> int:
        m, n = len(grid), len(grid[0])
        DIRS = ((-1, 0), (1, 0), (0, -1), (0, 1))
        fresh_size = 0
        rot_queue = deque()
        
        def bfs(queue: deque, time: int)->int:
            nonlocal fresh_size
            
            while queue:
                curr_size = len(queue) # 当前腐蚀队列的长度
                
                for _ in range(curr_size):
                    (r, c) = queue.popleft()
                    for dr, dc in DIRS:
                        nr, nc = r+dr, c+dc
                        if 0<=nr<m and 0<=nc<n and grid[nr][nc] == 1:
                            grid[nr][nc] = 2
                            queue.append((nr, nc))
                            fresh_size -= 1 # 腐蚀完一个橘子了，新鲜的橘子个数减一
                
                if  queue:
                    time += 1
                            
            return time
        
        for r in range(m):  # 将图中所有的初始烂橘子和新鲜橘子全部入队
            for c in range(n):
                if grid[r][c] == 2:
                    rot_queue.append((r, c))
                if grid[r][c] == 1:
                    fresh_size += 1
                    
        time = bfs(rot_queue, 0)
        
        if fresh_size != 0:
            return -1
        
        return time
                

              
       
