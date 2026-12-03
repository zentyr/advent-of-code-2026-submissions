import sys 
from pathlib import Path 
from collections import deque
import heapq
import math 


INPUT_FILE = "input.txt"
OUTPUT_FILE = "output.txt"

BASE_DIR = Path(__file__).resolve().parent
sys.stdin = open(BASE_DIR / INPUT_FILE, "r")
sys.stdout = open(BASE_DIR / OUTPUT_FILE, "w")

debug_flag = 1

def debug(line):
    if debug_flag:
        print(line,file=sys.stderr)


def read_input():
    return sys.stdin.read().rstrip("\n").splitlines()

maps = "roygbv"
inds = {}
for i in range(len(maps)):
    inds[maps[i]] = i



def solve(lines):
    inds = set()
    inds1 = []
    n = len(lines)
    m = len(lines[0])

    for i in range(n):
        for j in range(m):
            if lines[i][j]=='#':
                inds.add((i,j))
                inds1.append((i, j))

    ans = 0
    for i in range(len(inds1)-1):
        for j in range(i+1,len(inds1)):
            dx,dy = inds1[j][0]-inds1[i][0], inds1[j][1]-inds1[i][1]
            c = (inds1[i][0]-dy,inds1[i][1]+dx)
            d = (inds1[j][0]-dy,inds1[j][1]+dx)
            if c in inds and d in inds:
                ans+=1

    return ans//2

lines = read_input()
ans = solve(lines)
print(ans)