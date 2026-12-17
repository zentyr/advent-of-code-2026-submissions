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

def dist2(p,q):
    return (p[0]-q[0])**2+(p[1]-q[1])**2

def oct(x):
    if not x:
        return 0
    digs = []
    while x:
        digs.append(x%8)
        x=x//8
    #print(f'nums')
    return int("".join(map(str,reversed(digs))))

def bksp(x):
    return x//10

def replace(x,a,b):
    debug(f"replace {x} {a}->{b}")
    x = list(str(x)) 
    debug(f"x is {x}")
    for i,dig in enumerate(x):
        if int(dig)==a:
            x[i]=str(b)
    return int("".join(x))

def append(x,a):
    return x*10+a 

def multiply(x,a):
    return x*a 

def divide(x,a):
    return x//a 

def dfs(x,cur_depth,ops,ans):
    ans.add(x)
    if cur_depth>=3:
        return 

    for op in ops:
        if op=="[oct]":
            newx = oct(x)
        elif op=="[bksp]":
            newx = bksp(x)
        elif op[1]=='*':
            newx = multiply(x,int(op[2:-1]))
        elif op[1]=='/':
            newx = divide(x,int(op[2:-1]))
        elif op.find("->")!=-1:
            ind = op.find("->")
            newx = replace(x,int(op[1:ind]),int(op[ind+2:-1]))
        else:
            newx = append(x,int(op[1:-1]))
        if newx not in ans:
            ans.add(newx)
            dfs(newx,cur_depth+1,ops,ans )

def solve(lines):
    ops = list(lines[0].split())
    ans = set([0]) 
    #dfs(0,0,ops,ans)
    #debug(f"ans is {ans}"")

    q = [(0,0)]
    while q:
        x,curd = q.pop(0)
        newx = -1 
        for op in ops:
            if op=="[oct]":
                newx = oct(x)
            elif op=="[bksp]":
                newx = bksp(x)
            elif op[1]=='*':
                newx = multiply(x,int(op[2:-1]))
            elif op[1]=='/':
                newx = divide(x,int(op[2:-1]))
            elif op.find("->")!=-1:
                ind = op.find("->")
                newx = replace(x,int(op[1:ind]),int(op[ind+2:-1]))
                if newx==x:
                    continue 
            else:
                newx = append(x,int(op[1:-1]))
            if newx>9999:
                continue
            if newx not in ans:
                ans.add(newx)
                q.append((newx,curd+1))
    debug(f"ans is {ans}")
    return sum(list(ans))

lines = read_input()
ans = solve(lines)
print(ans)