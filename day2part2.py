from collections import Counter
waypoint = "oygbvr"

with open("day2input.txt", "r") as file:
    data = file.read().strip().lower()
counts = Counter(data)
total = 0
penalty = 0 # take penalty each time a letter differs
for i in range(5, -1, -1):
    if counts[waypoint[i]] > 0:
        total -= penalty # account for the loss in distance
        penalty = 0
        total += counts[waypoint[i]] * 6 # total counts of letter * value of letter
    penalty += 1
print(total)