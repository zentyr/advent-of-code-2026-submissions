program = open("input2.txt").read().strip()

dist = 6 * len(program)

if 'o' in program:
    dist -= 5
elif 'y' in program:
    dist -= 4
elif 'g' in program:
    dist -= 3
elif 'b' in program:
    dist -= 2
elif 'v' in program:
    dist -= 1

print(dist)