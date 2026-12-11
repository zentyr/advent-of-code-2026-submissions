with open("input4.txt") as f:
    barcodes = [line.rstrip() for line in f]

barcodes = ["".join(barcodes)]
    
def min_repeating_substring_thing(barcode):
    length = len(barcode)
    for repeating_substring_thing in range(1, length + 1):
        char_map = {}
        for i in range(repeating_substring_thing):
            char_map[i] = '?'
        for j in range(len(barcode)):
            char = barcode[j]
            if char == '?':
                continue
            elif char_map[j % repeating_substring_thing] == '?':
                char_map[j % repeating_substring_thing] = char
            elif char_map[j % repeating_substring_thing] != char:
                break
        else:
            return repeating_substring_thing

print(sum(min_repeating_substring_thing(barcode) for barcode in barcodes))