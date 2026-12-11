import sys
from z3 import Real, Solver, sat
sys.setrecursionlimit(10**6)
input = sys.stdin.readline

def insplit():
    return input().strip().split()

# lines = sys.stdin.readlines()
# for line in lines:
#     line = line.strip()
#     if line == "":
#         break

class customDict(dict):
    def __missing__(self, key):
        self[key] = Real(key)
        return self[key]
    
with open("input.txt") as f:
    lines = f.readlines()
    variables = customDict()
    s = Solver()
    
    for line in lines:
        line = line.strip()
        
        if "is at" in line:
            line = line.split()
            point = line[-1].split(',')
            
            variables[line[0]+"x"] = Real(line[0]+"x")
            variables[line[0]+"y"] = Real(line[0]+"y")
            
            s.add(variables[line[0]+"x"] == int(point[0]))
            s.add(variables[line[0]+"y"] == int(point[1]))
            
        elif "is between" in line:
            line = line.split()
            
            variables[line[0]+"x"] = Real(line[0]+"x")
            variables[line[0]+"y"] = Real(line[0]+"y")
            
            s.add(variables[line[0]+"x"] == (variables[line[-3]+"x"]+variables[line[-1]+"x"])/2)
            s.add(variables[line[0]+"y"] == (variables[line[-3]+"y"]+variables[line[-1]+"y"])/2)
            
        else:
            line = line.split()
            point = line[2].split(',')
            x = int(point[0][1::]) if point[0][0] == '+' else int(point[0])
            y = int(point[1][1::]) if point[1][0] == '+' else int(point[1])
            
            variables[line[0]+"x"] = Real(line[0]+"x")
            variables[line[0]+"y"] = Real(line[0]+"y")
            
            s.add(variables[line[0]+"x"] == x+variables[line[-1]+"x"])
            s.add(variables[line[0]+"y"] == y+variables[line[-1]+"y"])
        
                
                
    print(s.check() == sat)
    # print(s.model())
    print(s.model()[variables["SHOVELx"]], s.model()[variables["SHOVELy"]])
    print(s.model()[variables["Xx"]], s.model()[variables["Xy"]])
            
                
    
        
                
                