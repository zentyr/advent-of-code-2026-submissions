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
    seed = lines[0].strip().split()[1]
    start = int(lines[1].strip().split()[2])
    length = int(lines[2].strip().split()[2])
    i = 1
    while len(seed) < start+length:
        seed += seed[i-1:i+i-1:][::-1]
        i+=1
        # print(seed)
    # print(seed)
    print(seed[start-1:start+length-1])
    
    
        
                
                