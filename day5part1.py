with (open("input5.txt") as f):
    buttons = f.read().split()

reachable = {0}

for button1 in buttons:
    if "oct" in button1:
        value1 = int(format(0, "o"))
    elif "bksp" in button1:
        value1 = 0 // 10
    elif button1[1] == "*":
        value1 = 0
    elif button1[1] == "/":
        value1 = 0 // int(button1[2])
    elif "->" in button1:
        a = button1[1]
        b = button1[4]
        value1 = int(str(0).replace(a, b))
    else:
        value1 = int(button1[1])
    reachable.add(value1)
    
    for button2 in buttons:
        if "oct" in button2:
            value2 = int(format(value1, "o"))
        elif "bksp" in button2:
            value2 = value1 // 10
        elif button2[1] == "*":
            value2 = value1 *int(button2[2])
        elif button2[1] == "/":
            value2 = value1 // int(button2[2])
        elif "->" in button2:
            a = button2[1]
            b = button2[4]
            value2 = int(str(value1).replace(a, b))
        else:
            value2 = value1 * 10 + int(button2[1])
        reachable.add(value2)
        
        for button3 in buttons:
            if "oct" in button3:
                value3 = int(format(value2, "o"))
            elif "bksp" in button3:
                value3 = value2 // 10
            elif button3[1] == "*":
                value3 = value2 * int(button3[2])
            elif button3[1] == "/":
                value3 = value2 // int(button3[2])
            elif "->" in button3:
                a = button3[1]
                b = button3[4]
                value3 = int(str(value2).replace(a, b))
            else:
                value3 = value2 * 10 + int(button3[1])
            reachable.add(value3)
            
print(sum(reachable))