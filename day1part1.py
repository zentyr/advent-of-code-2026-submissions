from pathlib import Path
from collections import defaultdict
from heapq import heappush, heappop
import math

input_path = Path(__file__).with_name("day1input.txt")

with input_path.open(encoding="utf-8") as file:
    input = [int(line.strip()) for line in file if line.strip()]

print(f"IDs processed: {len(input)}")

counts = defaultdict(int)

for n in input:
    counts[n] += 1

# make a min-heap of size k=3, to find the 3 most frequent elements
heap = []
k = 3

for n, count in counts.items():
    heappush(heap, (count, n))

    # trim the heap back down to k (3)
    if len(heap) > k:
        heappop(heap)

most_frequent_ids = [n for _, n in heap]
print(f"Most Frequent {k} IDs: {most_frequent_ids}")
print(f"Product: {math.prod(most_frequent_ids)}")