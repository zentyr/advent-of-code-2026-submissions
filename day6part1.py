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
    adj = {}
    for line in lines:
        src,dsts = line.split("-")
        for dst in dsts.split(","):
            if src not in adj:
                adj[src]=set()
            if dst not in adj:
                adj[dst]=set()
            adj[src].add(dst)
            adj[dst].add(src)
    cur = set(adj.keys())
    debug(len(list(adj.keys())))
    while len(cur)>1:
        outer = set()
        for u in cur:
            curans = 0
            if u not in adj:
                continue 
            for v in adj[u]:
                if v in cur:
                    curans+=1 
            if curans<4:
                outer.add(u)
        for u in outer:
            cur.remove(u)
    return list(cur)[0]
    return ans

lines = read_input()
ans = solve(lines)
print(ans)