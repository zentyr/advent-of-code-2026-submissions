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
        coords[line[:at_ind-4]] = (valx,valy)
    while "SHOVEL" not in coords:
        for line in from_lines:
            from_ind = line.find("from")
            is_ind = line.find("is")
            debug(line[is_ind+3:from_ind-1])

            deltax,deltay = line[is_ind+3:from_ind-1].split(",")
            target = line[:is_ind-1]
            reference = line[from_ind+5:]
            if reference not in coords:
                continue
            if deltax[0]=='+':
                deltax = int(deltax[1:])
            else:
                deltax = -1*int(deltax[1:])

            if deltay[0]=='+':
                deltay = int(deltay[1:])
            else:
                deltay = -1*int(deltay[1:])
            coords[target]=(coords[reference][0]+deltax,coords[reference][1]+deltay)
        for line in between_lines:
            is_ind = line.find("is")
            target = line[:is_ind-1]

            and_ind = line.find("and")

            ref_1 = line[is_ind+11:and_ind-1]
            ref_2 = line[and_ind+4:]

            if ref_1 not in coords or ref_2 not in coords:
                continue 
            x1,y1 = coords[ref_1]
            x2,y2=coords[ref_2]

            coords[target]=((x1+x2)//2,(y1+y2)//2)
    return coords["SHOVEL"]
    return ans

lines = read_input()
ans = solve(lines)
print(ans)