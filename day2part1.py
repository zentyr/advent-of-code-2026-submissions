waypoint = "roygbv"

#starting at r, o +1, next r is +6
with open("day2input.txt", "r") as file:
    data = file.read().strip().lower()
total = 0
cur = 0
for i in data:
    if i in waypoint: # ignore invalid chars
        cur += 1 # finding the next waypoint after current
        total += 1 # moves at least 1 per iteration
        if cur > 5:
            cur = 0 # cant be longer than strlen roygbv
        while waypoint[cur] != i:
            total += 1
            cur += 1
            if cur > 5:
                cur = 0 # cant be longer than strlen roygbv
print(total)