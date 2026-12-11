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

dic = {}
result = 0

def hash(a, b):
    res = 0
    if b[0] == '*':
        res = a*int(b[1::])
    elif b[0] == '/':
        return a//int(b[1::])
    elif "->" in b:
        b = b.split('->')
        return int(str(a).replace(b[0], b[1]))
    elif b == "oct":
        res = int(oct(a)[2::])
    elif b == "bksp":
        if a//10 == 0:
            return 0
        return a//10
    else:
        res = int(str(a)+b)
        
    if res//10000 > 0:
        return 0
    return res

def recur(line, curr):
    global result
    for token in line:
        curr2 = hash(curr, token)
        # print(curr2)
        if curr2 not in dic.keys():
            result += curr2
            dic[curr2] = True
            recur(line, curr2)
        
    
with open("input.txt") as f:
    line = f.readlines()[0].strip().split()
      
    for i in range(len(line)):
        line[i] = line[i][1:-1]
    
    recur(line, 0)
                
    # print(sorted(dic.items()))
    print(result)
    
        
                
                