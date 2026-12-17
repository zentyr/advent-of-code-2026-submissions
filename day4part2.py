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
    ans = 0
    # no change lol?
    lines = [''.join(lines)]
    debug(f"lines is {lines}")
    for line in lines:
        curans = len(line)
        n = len(line)
        orig = list(line)
        for window in range(1,n):
            yes = 1
            line = list(orig)
            for start in range(window,n,window):
                for j in range(start,min(n,start+window)):
                    if line[j]!=line[j-start]:
                        if line[j-start]=='?':
                            line[j-start]=line[j]
                        elif line[j]!='?' and line[j-start]!='?':
                            yes = 0
            if yes:
                curans = window
                break 
            #debug(f"line {line} gives {curans}")
        ans+=curans
    return ans

lines = read_input()
ans = solve(lines)
print(ans)