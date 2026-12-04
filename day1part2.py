counts = {}
for line in open("input.txt"):
    num = int(line.strip())
    counts[num] = 0 if num not in counts else counts[num] + 1
    
max_count_1 = -999999999999
max_key_1 = 0
for key in counts:
    if counts[key]*-1 > max_count_1:
        max_count_1 = counts[key]*-1
        max_key_1 = key
        
counts[max_key_1] = 99
        
max_count_2 = -999999999999
max_key_2 = 0
for key in counts:
    if counts[key]*-1 > max_count_2:
        max_count_2 = counts[key]*-1
        max_key_2 = key
        
counts[max_key_2] = 99

max_count_3 = -999999999999
max_key_3 = 0
for key in counts:
    if counts[key]*-1 > max_count_3:
        max_count_3 = counts[key]*-1
        max_key_3 = key

print(max_key_1 * max_key_2 * max_key_3)
        