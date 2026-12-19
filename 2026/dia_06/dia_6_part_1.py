GRAPH = {}
DEGREE = {}
BORDER = set()
NEXT_BORDER = set()
REMOVED = set()

while True:
    try:
        id, cons = input().split("-")
        id =  int(id)
        if not id in GRAPH:
            GRAPH[id] = []

        for con in cons.split(","):
            neighbour = int(con)
            if not neighbour in GRAPH:
                GRAPH[neighbour] = []
            GRAPH[neighbour].append(id)
            GRAPH[id].append(neighbour)
    except: break

for i in GRAPH:
    DEGREE[i] = len(GRAPH[i])
    if DEGREE[i] <= 3:
        BORDER.add(i)

while len(BORDER) > 1:
    NEXT_BORDER = set()
    for id in BORDER:
        REMOVED.add(id)

        for neighbour in GRAPH[id]:
            if neighbour in REMOVED:
                continue

            DEGREE[neighbour] -= 1
            if DEGREE[neighbour] <= 3:
                NEXT_BORDER.add(neighbour)
    BORDER = NEXT_BORDER

ans = 0
for id in BORDER:
    ans = id

print(ans) # 625