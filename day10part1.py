import sys
from collections import deque
sys.setrecursionlimit(10**6)
input = sys.stdin.readline

def insplit():
    return input().strip().split()

# lines = sys.stdin.readlines()
# for line in lines:
#     line = line.strip()
#     if line == "":
#         break

with open("input.txt") as f:
    lines = f.readlines()

    grids = []
    grid = []    
    for i in range(len(lines)):
        line = lines[i].strip()
        if len(line) == 0:
            grids.append(grid)
            grid = []
        else:
            grid.append(list(line))
    grids.append(grid)
        
    def calcScore(grid):
        # each robot stores distance
        n = len(grid)
        m = len(grid[0])
        
        # indices of robots and shelters
        robots = []
        shelters = []
        for i in range(n):
            for j in range(m):
                if grid[i][j] == '@':
                    robots.append((i, j))
                elif grid[i][j] == 'S':
                    shelters.append((i, j))
        
        # find distance of each robot to each shelter
        def floodFill(robot):
            q = deque()
            q.append([robot[0], robot[1], 0])
            
            steps = [[-1] * m for _ in range(n)]
            steps[robot[0]][robot[1]] = 0

            while q:
                i, j, step = q.popleft()
                for dx, dy in [[0, 1],[1, 0],[0, -1],[-1, 0]]:
                    x, y = i+dx, j+dy
                    if x < n and x >= 0 and y < m and y >= 0:
                        if steps[x][y] == -1:
                            if grid[x][y] == 'S':
                                return step+1
                            elif grid[x][y] == '.':
                                steps[x][y] = step+1
                                q.append([x, y, step+1])

        score = 0
        for robot in robots:
            score += floodFill(robot)
        print(score)
        return score
              
    res = 1    
    for g in grids:
        res *= calcScore(g)
        
    print(res)