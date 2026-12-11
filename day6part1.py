import sys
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
    n = 0
    for line in lines:
        n = max(n, int(line.split('-')[0]))
        
    graph = [[] for _ in range(n)]    
    for line in lines:
        line = line.strip()
        i = int(line.split('-')[0])
        edges = line.split('-')[1].split(',')
        for edge in edges:
            graph[i-1] += [int(edge)-1]
            graph[int(edge)-1] += [i-1]
    last = -1
    while True:
        q = []
        for node in range(n):
            if len(graph[node]) == 2:
                q += [node]
        
        if len(q) == 0:
            for node in range(n):
                if len(graph[node]) == 1:
                    q += [node]
                    
        if len(q) == 0:
            break
    
        for node in q:
            for v in graph[node]:
                graph[v].remove(node)
                last = v
            graph[node] = []
            # print(graph)
    

    print(last+1)
    
        
                
                