char_counter = 1
dist = 0
chars = ['r', 'o', 'y', 'g', 'b', 'v']
for char in open("input2.txt").read().strip():
    while True:
        if char != chars[char_counter]:
            char_counter = (char_counter + 1) % 6
            dist += 1
        else:
            char_counter = (char_counter + 1) % 6
            dist += 1
            break

print(dist)
