from pathlib import Path
from collections import Counter

input_path = Path(__file__).with_name("day2input.txt")

with input_path.open(encoding="utf-8") as file:
    instructions = file.read().strip()

print(f"Instructions processed: {len(instructions)}")

colors = "roygbv"
period = len(colors)

counts = Counter(instructions)

# best order is "r"s then go backwards
# the cumulative loss is r to the farthest color reached
offsets = [colors.index(c) for c in counts if c != "r"]
loss = period - min(offsets) if offsets else 0

distance = len(instructions) * period - loss

print(f"{distance=}")