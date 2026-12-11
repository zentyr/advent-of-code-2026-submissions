with (open("input5.txt") as f):
    buttons = f.read().split()

reachable = {0}
for button_mash in range(20):
    for value in list(reachable):
        for button in buttons:
            if "oct" in button:
                new_value = int(format(value, "o"))
            elif "bksp" in button:
                new_value = value // 10
            elif button[1] == "*":
                new_value = value * int(button[2])
            elif button[1] == "/":
                new_value = value // int(button[2])
            elif "->" in button:
                a = button[1]
                b = button[4]
                new_value = int(str(value).replace(a, b))
            else:
                new_value = value * 10 + int(button[1])
            if new_value < 10000:
                reachable.add(new_value)
            
                
print(sum(reachable))