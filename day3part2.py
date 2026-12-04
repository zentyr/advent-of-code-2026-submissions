grid = [list(row) for row in open("input3.txt").read().strip().split("\n")]
rows = len(grid)
count = 0
row_len = len(grid[0])
for row in range(rows):
    for col in range(row_len):
        if grid[row][col] == '#':
            square_size = 1
            while row + square_size < rows and col + square_size < row_len:
                shift = 0
                while row + square_size + shift < rows and col - shift >= 0:
                    if col + square_size < row_len and grid[row + shift][col + square_size] == '#' and grid[row + square_size][col - shift] == '#' and grid[row + square_size + shift][col + square_size - shift] == '#':
                            count += 1
                    shift += 1
                square_size += 1

print(count)