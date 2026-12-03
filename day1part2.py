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

# make a max-heap of size k=3, to find the 3 least frequent elements
heap = []
k = 3

for n, count in counts.items():
    heappush(heap, (-count, n))  # push negative count bc python this is a min heap by default

    # trim the heap back down to k (3)
    if len(heap) > k:
        heappop(heap)

least_frequent_ids = [n for _, n in heap]
print(f"Least Frequent {k} IDs: {least_frequent_ids}")
print(f"Product: {math.prod(least_frequent_ids)}")