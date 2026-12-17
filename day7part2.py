import sys 
from pathlib import Path 
from collections import deque
import heapq
import math 

from z3 import *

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

def map_point(name,coords):
    if name not in coords:
        coords[name]=(Real(name+"_x"),Real(name+"_y"))
    return coords[name]

def solve(lines):
    solver = Solver()
    at_lines = []
    from_lines = []
    between_lines = []
    for line in lines:
        if "is at" in line:
            at_lines.append(line)
        elif "is between" in line:
            between_lines.append(line)
        else:
            from_lines.append(line)

    coords = {}
    for line in at_lines:
        at_ind = line.find("at")
        valx,valy = map(int,line[at_ind+3:].split(','))

        x,y = map_point(line[:at_ind-4],coords)
        solver.add(x==valx,y==valy)
    
    for line in from_lines:
        from_ind = line.find("from")
        is_ind = line.find("is")
        debug(line[is_ind+3:from_ind-1])

        deltax,deltay = line[is_ind+3:from_ind-1].split(",")
        target = line[:is_ind-1]
        reference = line[from_ind+5:]
        
        if deltax[0]=='+':
            deltax = int(deltax[1:])
        else:
            deltax = -1*int(deltax[1:])

        if deltay[0]=='+':
            deltay = int(deltay[1:])
        else:
            deltay = -1*int(deltay[1:])

        tx,ty = map_point(target,coords)
        rx,ry = map_point(reference,coords)
        solver.add(tx==rx+deltax,ty==ry+deltay)
    for line in between_lines:
        is_ind = line.find("is")
        target = line[:is_ind-1]

        and_ind = line.find("and")

        ref_1 = line[is_ind+11:and_ind-1]
        ref_2 = line[and_ind+4:]

        x1,y1 = map_point(ref_1,coords)
        x2,y2= map_point(ref_2,coords)
        tx,ty = map_point(target,coords)

        solver.add(2*tx==x1+x2,2*ty==y1+y2)

    solver.check()
    x,y = coords["X"]

    ansx,ansy = solver.model()[x],solver.model()[y]

    # can the answer not be unique? i hope not
    solver.add(Or(x!=ansx,y!=ansy))
    if solver.check()!=unsat:
        print("not unique somehow")
    return (ansx,ansy)

lines = read_input()
ans = solve(lines)
print(ans)