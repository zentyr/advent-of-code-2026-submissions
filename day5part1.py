import sys
input = sys.stdin.readline

def insplit():
    return input().strip().split()

# lines = sys.stdin.readlines()
# for line in lines:
#     line = line.strip()
#     if line == "":
#         break

def hash(a, b):
    if b[0] == '*':
        return a*int(b[1::])
    elif b[0] == '/':
        return a//int(b[1::])
    elif "->" in b:
        b = b.split('->')
        return int(str(a).replace(b[0], b[1]))
    elif b == "oct":
        return int(oct(a)[2::])
    elif b == "bksp":
        if a//10 == 0:
            return 0
        return a//10
    
    return int(str(a)+b)
    
with open("input.txt") as f:
    line = f.readlines()[0].strip().split()
    res = 0
      
    for i in range(len(line)):
        line[i] = line[i][1:-1]
    dic = {}
    
    for i in range(len(line)):
        curr = hash(0, line[i])
        if curr not in dic.keys():
            res += curr
            dic[curr] = True
        for j in range(len(line)):
            curr2 = hash(curr, line[j])
            if curr2 not in dic.keys():
                res += curr2
                dic[curr2] = True
                # print(curr, line[j])
            
            for k in range(len(line)):
                curr3 = hash(curr2, line[k])
                if curr3 not in dic.keys():
                    res += curr3
                    dic[curr3] = True
                
    # print(sorted(dic.items()))
    print(res)
    
        
                
                