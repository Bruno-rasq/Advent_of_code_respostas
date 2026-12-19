def setdisplay(display, button):

    if button == "[bksp]":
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

    return display


def dfs(buttons, display):

    STACK = [display]
    VISITEDS = set()

    while STACK:
        display = STACK.pop()

        if display in VISITEDS: continue

        VISITEDS.add(display)

        for btn in buttons:
            nextdisplay = setdisplay(display, btn)
            if len(nextdisplay) > 4: continue

            if nextdisplay not in VISITEDS:
                STACK.append(nextdisplay)

    return sum(map(int, VISITEDS))


buttons = [button for button in input().split(" ")]
ans = dfs(buttons, "0")

print(ans) ## 38184659