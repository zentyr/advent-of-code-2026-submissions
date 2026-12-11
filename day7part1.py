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
    coords = {}
    incomplete = [] # type 0 or type 1, 0 is between 1 is from
    
    for line in lines:
        line = line.strip()
        
        if "is at" in line:
            line = line.split()
            point = line[-1].split(',')
            coords[line[0]] = (int(point[0]), int(point[1]))
            
        elif "is between" in line:
            line = line.split()
            if line[-3] in coords and line[-1] in coords:
                coords[line[0]] = ((coords[line[-3]][0]+coords[line[-1]][0])/2, (coords[line[-3]][1]+coords[line[-1]][1])/2)
            else:
                incomplete.append([0 , line[0], line[-3], line[-1]]) # 0, Point, A, B
        else:
            line = line.split()
            point = line[2].split(',')
            if line[-1] in coords:
                x = int(point[0][1::]) if point[0][0] == '+' else int(point[0])
                y = int(point[1][1::]) if point[1][0] == '+' else int(point[1])
                coords[line[0]] = (x+coords[line[-1]][0], y+coords[line[-1]][1])
            else:
                incomplete.append([1, line[0], point[0], point[1], line[-1]]) # 1, Point, X, Y, From point
    while len(incomplete) > 0:
        removal = []
        found = False
        for curr in incomplete:
            if curr[0] == 0:
                if curr[2] in coords and curr[3] in coords:
                    coords[curr[1]] = ((coords[curr[2]][0]+coords[curr[3]][0])/2, (coords[curr[2]][1]+coords[curr[3]][1])/2)
                    removal.append(curr)
                    if curr[1] == "SHOVEL":
                        found = True
                        break
            else:
                if curr[-1] in coords:
                    x = int(curr[2][1::]) if curr[2][0] == '+' else int(curr[2])
                    y = int(curr[3][1::]) if curr[3][0] == '+' else int(curr[3])
                    
                    coords[curr[1]] = (x+coords[curr[-1]][0], y+coords[curr[-1]][1])
                    removal.append(curr)
                    if curr[1] == "SHOVEL":
                        found = True
                        break
        if found:
            break
                    
        incomplete = [x for x in incomplete if x not in removal]
            
    print(coords["SHOVEL"])
            
                
    
        
                
                