import sys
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
    res = 0
    
    for i in range(1, len(lines[0])-1):
        for j in range(len(lines)-i):
            for k in range(len(lines[0])-i):
                if lines[j][k] == '#' and lines[j+i][k] == '#' and lines[j][k+i] == '#' and lines[j+i][k+i] == '#':
                    res+=1

            
    print(res)
    
        
                
                