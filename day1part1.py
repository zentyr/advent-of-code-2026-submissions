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
    dic = {}
    for line in lines:
        if (int(line.strip()) not in dic):
            dic[int(line.strip())] = 0
        dic[int(line.strip())] += 1

    sortedDict = sorted(dic, key=dic.get, reverse=True)[:3]
    print(sortedDict[0]*sortedDict[1]*sortedDict[2])
    
        
                
                