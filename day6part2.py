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
    corners = [v for v in adj if len(adj[v])==2]

    top_left = corners[0]
    bottom_right = None 
    other_corners = []

    def bfs(src):
        dists = {src:0}
        q =  [(src,0)]
        while q:
            cur,d = q.pop(0)
            for v in adj[cur]:
                if v not in dists:
                    dists[v]=d+1
                    q.append((v,d+1))
            if d==40 and len(adj[cur])==2:
                other_corners.append(cur)
            elif d==80:
                bottom_right = cur 
        return dists 

    dist_a = bfs(top_left)
    for top_right,bottom_left in [list(other_corners),list(reversed(other_corners))]:
        dist_b = bfs(top_right)
        dist_c = bfs(bottom_left )

        def coord(v):
            return ((dist_a[v]-dist_c[v]+40)//2, (dist_a[v]-dist_b[v]+40)//2)

        coord1,coord2,coord3,coord2026 = coord("1"),coord("2"),coord("3"),coord("2026")

        # consider a transfomration consisting of rotation and translation defined by matrix
        # [[a,-b],[b,a]]  -> X1 = ax_1-by_1+tx Y1=bx_1+ay_1+ty X2=ax_2-by_2+tx Y2=bx_2 +ay_2+ty
        # suppose ux = (x_2-x_1)  uy = (y_2-y_1) vx = (X2-X1) vy = (y2-Y1) 
        # vx = ux*a - uy*b vy = uy*a + ux*b -> ux^2*a - ux*uy*b=ux*vx and uy^2*a + ux*uy*b=uy*vy
        # (ux^2+uy^2)*a = ux*vx+uy*vy -> (ux*vx + uy*vy)/(ux^2+uy^2)=a

        # b = (ux*vy - uy*vx)/(ux^2+uy^2)

        X1,Y1,X2,Y2,X3,Y3 = 47,30,29,59,56,35
        (x1,y1),(x2,y2),(x3,y3) = coord1,coord2,coord3 

        ux = x2-x1
        uy = y2-y1 

        vx = X2-X1 
        vy = Y2-Y1 

        a = (ux*vx+uy*vy)/(ux**2+uy**2)
        b = (ux*vy-uy*vx)/(ux**2+uy**2)

        tx = X1-a*x1+b*y1 
        ty = Y1-b*x1-a*y1 

        if a*x3-b*y3+tx==X3 and b*x3+a*y3+ty==Y3:
            x2026,y2026 = coord2026 
            return (a*x2026-b*y2026+tx, b*x2026+a*y2026+ty)

    return ans

lines = read_input()
ans = solve(lines)
print(ans)