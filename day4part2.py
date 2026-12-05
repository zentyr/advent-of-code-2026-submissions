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
    # Part 1
    # lines = f.readlines()
    lines = ["".join(f.read().splitlines())]
    res = 0
      
    for line in lines:
        line = line.strip()
        curr = 1
        for i in range(1, len(line)+1):
            curr = i
            arr = ['?']*i
            it = True
            for j in range(len(line)):
                # print(arr[(j+1)%len(arr)-1])
                
                if line[j] != '?':
                    if (arr[(j+1)%len(arr)-1] == '?' or arr[(j+1)%len(arr)-1] == line[j]):
                        arr[(j+1)%len(arr)-1] = line[j]
                        
                    else:
                        it = False
                        break
            # print(arr)
                
            if it:
                break
        res += curr
    
            
    print(res)
    
        
                
                