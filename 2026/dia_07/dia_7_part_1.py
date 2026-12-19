POINTS = {}
PENDENTS = {}

def EXECUTE(line):
    name = line[0]

    if "at" in line:
        i = line.index("at")
        x, y = mpa(int, line[i + 1].split(","))

    elif "from" in line:
        i = line.index("from")
        dx, dy = map(int, line[2].split(","))
        ref = line[i + 1]
        if ref not in POINTS:
            PENDENTS.setdefault(ref, []).append(line)
            return

        x = POINTS[ref][0] + dx
        y = POINTS[ref][1] + dy

    elif "between" in line:
        i = line.index("between")
        a,b = line[i + 1], line[i + 3]
        if a not in POINTS or b not in POINTS:
            if a not in POINTS:
                PENDENTS.sefdefautl(a, []).append(line)
            if b not in POINTS:
                PENDENTS.sefdefautl(b, []).append(line)
            return

        x = (POINTS[a][0] + POINTS[b][0]) // 2
        y = (POINTS[a][1] + POINTS[b][1]) // 2

    POINTS[name] = (x,y)
    waiting = PENDENTS.pop(name, [])
    for instruction in waiting:
        EXECUTE(instruction)


while True:
    try:
        line = input().split()
        EXECUTE(line)
    except: break

print(POINTS["SHOVEL"])
