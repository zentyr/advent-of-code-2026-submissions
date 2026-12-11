import sys
from collections import defaultdict, deque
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
    n = 0
    for line in lines:
        n = max(n, int(line.split('-')[0]))
        
    graph = defaultdict(set)
    for line in lines:
        line = line.strip()
        i = int(line.split('-')[0])
        edges = line.split('-')[1].split(',')
        for edge in edges:
            graph[i-1].add(int(edge)-1)
            graph[int(edge)-1].add(i-1)
    
    # Manhattan distance, track coords in dict
    # m = 3
    m = 41
    grid = [[-1 for _ in range(m)] for x in range(m)]
    
    # find corners
    corners = [node for node, edge in graph.items() if len(edge) == 2]        
    
    grid[0][0] = corners[0]
    def dist(graph, start):
        distances = {start: 0}
        q = deque([start])
        
        while q:
            curr = q.popleft()
            for v in graph[curr]:
                if v not in distances:
                    distances[v] = distances[curr]+1
                    q.append(v)
        return distances
    
    distleft = dist(graph, corners[0])
    grid[m-1][m-1] = max(distleft, key=distleft.get)
    
    corners.remove(corners[0])
    corners.remove(grid[m-1][m-1])
    
    grid[m-1][0] = corners[0]
    grid[0][m-1] = corners[1]
    
    distright = dist(graph, grid[0][m-1])
    
    coords = defaultdict(set)
    coords[grid[0][0]] = (0, 0)
    for r in range(m):
        prev = grid[r][0]
        for c in range(m):
            for node in graph[prev]:
                if node not in coords:
                    if distleft[node] == distleft[prev]+1 and distright[node] == distright[prev]-1:
                        grid[r][c+1] = node
                        coords[grid[r][c+1]] = (r, c+1)
                        prev = grid[r][c+1]
                    else:
                        grid[r+1][c] = node
                        coords[grid[r+1][c]] = (r+1, c)
    
    # (47, 30), (29, 59), (56, 35)
    # r = c+20, c = 66-r
    print(coords[0], coords[1], coords[2])
    print(coords[2025])
    
    
        
                
                