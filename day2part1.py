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
    dic = {'r': 0, 'o': 1, 'y': 2, 'g': 3, 'b': 4, 'v': 5}
    line2 = lines[0]
    dist = 0
    curr = 'r'
    # order = ['r', 'v', 'b', 'g', 'y', 'o']
    line = ""
    count = {'r': 0, 'o': 0, 'y': 0, 'g': 0, 'b': 0, 'v': 0}

    for l in line2:
        count[l]+=1
    line = "r"*count['r']+"v"*count['v']+"b"*count['b']+"g"*count['g']+"y"*count['y']+"o"*count['o']
    for c in line2:
        if c == curr:
            dist += 6
        else:
            if dic[c] > dic[curr]:
                dist += dic[c]-dic[curr]
            else:
                dist += (6-dic[curr])+dic[c]

        curr = c
    print(dist)
    
        
                
                