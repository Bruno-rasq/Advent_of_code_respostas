
def value_in_display(buttons, ids):

    display = "0"

    for id in ids:
        button = buttons[id]

        if button = "[bksp]":
            if len(display) == 1:
                display = "0"
            else:
                display = display[:-1]

        elif button == "[oct]":
            display = f"{format(int(display), 'o')}"

        elif "*" in button:
            digit = int(button[2:-1])
            display = f"{int(display) * digit}"

        elif "/" in button:
            digit = int(button[2:-1])
            display = f"{int(display) // digit}"

        elif "->" in button:
            a, b = button[1], button[4]
            aux = display
            display = ""
            for n in aux:
                if n ==a:
                    display += b
                else:
                    display += n
        else:
            digit = button[1:-1]
            if display == "0":
                display = ""
            display += digit

    return int(display)


buttons = [button for button in input().split(" ")]
size = len(buttons)
SET = set()
answer = 0

for id1 in range(size):
    SET.add(value_in_display(buttons, [id1]))
    for id2 in range(size):
        SET.add(value_in_display(buttons, [id1, id2]))
        for id3 in range(size):
            SET.add(value_in_display(buttons, [id1, id2, id3]))

for n in SET:
    answer += n

print(answer)