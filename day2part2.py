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
    lines = lines[0]
    #debug(f'line: {line}')
    total = 0
    cur = 0

    cnts=[0]*6
    for x in lines:
        cnts[inds[x]]+=1

    for x in lines:
        next = cur
        while not cnts[next]:
            next = (next+5)%6
        cnts[next]-=1
        dist = next-cur if next>cur else next-cur+6
        total+=dist
        cur = next
    return total
   

lines = read_input()
ans = solve(lines)
print(ans)