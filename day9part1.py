import sys
import math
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
    grid = f.readlines()
    
    # holy crap this is netwalk
    # F 7 L J
    
    t = {'|': 2, '-': 3, 'F': 5, '7': 7, 'L': 11, 'J': 13}
    
    n = len(grid)
    for i in range(n):
        grid[i] = list(grid[i].strip())
    m = len(grid[0])
    
    def find(grid, i, j):
        # 0 is block, 1 is connection, 2 is free
        status = [2, 2, 2, 2] # up, down, left, right
        
        if i == 0: # up
            status[0] = 0
        else:
            if grid[i-1][j] == '#' or grid[i-1][j] == '-' or grid[i-1][j] == 'L' or grid[i-1][j] == 'J':
                status[0] = 0
            elif grid[i-1][j] == '|' or grid[i-1][j] == 'F' or grid[i-1][j] == '7':
                status[0] = 1
            
        if i == n-1: # down
            status[1] = 0
        else:
            if grid[i+1][j] == '#' or grid[i+1][j] == '-' or grid[i+1][j] == 'F' or grid[i+1][j] == '7':
                status[1] = 0
            elif grid[i+1][j] == '|' or grid[i+1][j] == 'J' or grid[i+1][j] == 'L':
                status[1] = 1
                
        if j == 0: # left
            status[2] = 0
        else:
            if grid[i][j-1] == '#' or grid[i][j-1] == '|' or grid[i][j-1] == 'J' or grid[i][j-1] == '7':
                status[2] = 0
            elif grid[i][j-1] == '-' or grid[i][j-1] == 'F' or grid[i][j-1] == 'L':
                status[2] = 1
                
        if j == m-1: # right
            status[3] = 0
        else:
            if grid[i][j+1] == '#' or grid[i][j+1] == '|' or grid[i][j+1] == 'F' or grid[i][j+1] == 'L':
                status[3] = 0
            elif grid[i][j+1] == '-' or grid[i][j+1] == 'J' or grid[i][j+1] == '7':
                status[3] = 1
        
        if (status[0] == 1 and status[1] == 1) or (status[2] == 0 and status[3] == 0):
            return '|'
        elif (status[2] == 1 and status[3] == 1) or (status[0] == 0 and status[1] == 0):
            return '-'
        elif (status[0] == 1 and status[2] == 1) or (status[1] == 0 and status[3] == 0):
            return 'J'
        elif (status[0] == 1 and status[3] == 1) or (status[1] == 0 and status[2] == 0):
            return 'L'
        elif (status[1] == 1 and status[3] == 1) or (status[0] == 0 and status[2] == 0):
            return 'F'
        elif (status[1] == 1 and status[2] == 1) or (status[0] == 0 and status[3] == 0):
            return '7'
            
        return '.'
    
    count = 1
    while count > 0:
        count = 0 # number of modified positions
        for i in range(n):
            for j in range(m):
                if grid[i][j] == '.':
                    grid[i][j] = find(grid, i, j)
                    if (grid[i][j] != '.'):
                        count += 1                
        
    def printGrid():
        for line in grid:
            print(line)
    
    
    time = 0
    for i in range(n):
        for j in range(m):
            if grid[i][j] != '.' and grid[i][j] != '#':
                time += t[grid[i][j]]*(1+i+1000*j)
                
    print(time)