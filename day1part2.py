from collections import defaultdict

with open("day1input.txt", "r") as file:
    data = file.read().split()
counts = defaultdict(int)
for x in data:
    counts[int(x)] += 1
sorted_counts = list(sorted(counts.items(), key=lambda item: item[1], reverse=True))
print(sorted_counts[-1][0]*sorted_counts[-2][0]*sorted_counts[-3][0])