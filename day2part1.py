from pathlib import Path

input_path = Path(__file__).with_name("day2input.txt")

with input_path.open(encoding="utf-8") as file:
    instructions = file.read().strip()

print(f"Instructions processed: {len(instructions)}")

color_offset = {c: i for i, c in enumerate("roygbv")}
period = len(color_offset)

# map the input (instructions) into numbers that are based on the index of instruction_set
# prepend 0, bc we start on "r"
positions = [0] + [color_offset[c] for c in instructions]

# distance needed to perform instructions, compare neighboring indices
distance = 0
for i in range(len(positions) - 1):
    distance += (positions[i+1] - positions[i]) % period or period

print(f"{distance=}")