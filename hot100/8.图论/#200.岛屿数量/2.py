from collections import deque

# 1. 起点先标 '#'，并装进双端队列启动水波纹
# 2. while 队列不空：popleft 弹出当前坐标，遍历 DIRS 四个方向的新坐标
# 3. 若新坐标不越界且是 '1'：立刻标 '#'，再 append 入队


class Solution:
    def numIslands(self, grid: list[list[str]]) -> int:
        if not grid or not grid[0]:
            return 0

        m, n = len(grid), len(grid[0])
        DIRS = ((-1, 0), (1, 0), (0, -1), (0, 1))
        count=0
        
        def bfs(r, c):
            grid[r][c] = '#'
            queue=deque([(r, c)])
            while queue:
                (nr,nc)=queue.popleft()
                for dr, dc in DIRS:
                    r, c = nr+dr, nc+dc
                    if 0<=r<m and 0<=c<n and grid[r][c] == '1':
                        grid[r][c] = '#'
                        queue.append([r, c])
        
        for r in range(m):
            for c in range(n):
                if grid[r][c] == '1':
                    count += 1
                    bfs(r, c)
                    
        return count