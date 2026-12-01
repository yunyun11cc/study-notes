from collections import deque

"""
有 numCourses 门课，编号从 0 到 numCourses - 1。
prerequisites 中的每对 [a, b] 表示必须先完成课程 b，才能学习课程 a。
如果存在一种能修完所有课程的顺序，返回 True，否则返回 False。

示例 1
输入：numCourses = 3, prerequisites = [[1, 0], [2, 1]]
输出：True
解释：可以依次学习 0、1、2。

示例 2
输入：numCourses = 2, prerequisites = [[1, 0], [0, 1]]
输出：False
解释：两门课程都要求先完成另一门。
"""


# 1. 建图：初始化邻接表 graph 和入度表 indegree，遍历 prerequisites（注意 [course, pre] 是 pre -> course）
# 2. 多源 BFS 起点：把所有 indegree == 0 的课程放入 deque，初始化计数器 count = 0
# 3. 弹出队头 u，count += 1；遍历 graph[u] 的每个后继 v，indegree[v] -= 1，降到 0 就入队；最后返回 count == numCourses


class Solution:
    def canFinish(self, numCourses: int, prerequisites: list[list[int]]) -> bool:
        n = len(prerequisites)
        pre_graph = [[] for _ in range(numCourses)]
        for i in range(n):
            pre_graph[prerequisites[i][1]].append(prerequisites[i][0])
        
        indegree = [0] * numCourses
        for i in range(len(pre_graph)):
            for j in range(len(pre_graph[i])):
                indegree[pre_graph[i][j]] +=1
        
        queue = deque()  
        for i in range(numCourses):
            if indegree[i] == 0:
                queue.append(i)
        
        def bfs(queue):
            count = 0
            while queue:
                curr_size = len(queue)
                
                for _ in range(curr_size):
                    u = queue.popleft()
                    count += 1 # 修完一门课程
                    if pre_graph[u]:
                        for v in pre_graph[u]:
                            indegree[v] -= 1 # 
                            if indegree[v] == 0:
                                queue.append(v)

            return count
        
        if bfs(queue) - numCourses == 0:
            return True
        else:
            return False

            
