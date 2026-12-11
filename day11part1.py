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
    acc = 2026
    
    for line in lines:
        line = line.strip().split()
        if len(line) == 9:
            cond = int(line[-1])
            dir = line[-2]
            
            if dir == ">" and acc <= cond:
                continue
            elif dir == "<" and acc >= cond:
                continue
        
        first, sign, second = line[2:5]
        
        if first == "acc":
            if sign == "-":
                acc = acc-int(second)
            else:
                acc = acc+int(second)
        else:   
            if sign == "-":
                acc = int(first)-acc
            else:
                acc = acc+int(first)
                
                
    print(acc)