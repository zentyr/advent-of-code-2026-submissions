grid = [list(row) for row in open("input3.txt").read().strip().split("\n")]
rows = len(grid)
count = 0
row_len = len(grid[0])
for row in range(rows):
    for col in range(row_len):
        if grid[row][col] == '#':
            square_size = 1
            while row + square_size < rows and col + square_size < row_len:
                if grid[row][col + square_size] == '#' and grid[row + square_size][col] == '#' and grid[row + square_size][col + square_size] == '#':
                    count += 1
                square_size += 1

print(count)