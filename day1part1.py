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

def solve(lines):
    maps = {}
    for line in lines:
        #debug(f'line: {line}')
        cur_i = int(line)
        if cur_i not in maps:
            maps[cur_i]=0
        maps[cur_i]+=1
    #debug(f'{maps}')
    arr = []
    for key,val in maps.items():
        arr.append((val,key))
    
    arr.sort()

    prod = 1
    for i in range(3):
        prod *= arr[-1-i][1]
    return prod 

lines = read_input()
#print(f'lines: {lines}')
ans = solve(lines)
print(ans)