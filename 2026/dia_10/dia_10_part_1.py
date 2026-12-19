from collections import deque

DELTAS = [(-1, 0), (0, 1), (1, 0), (0, -1)]
ANS = 1

def BFS(board, robot_coord):
    queue = deque()
    visiteds = set()
    visiteds.add(robot_coord)
    queue.append((*robot_coord, 0))

    while len(queue) != 0:
        x, y, steps = queue.popleft()
        if board[x][y] == "S": return steps
        for [dx, dy] in DELTAS:
            nx, ny = x + dx, y + dy
            if 0 <= nx < len(board) and 0 <= ny < len(board[0]):
                coord = (nx, ny)
                if coord not in visiteds:
                    if board[nx][ny] == "S" or board[nx][ny] == ".":
                        queue.append(( nx, ny, steps + 1))
                        visiteds.add(coord)
    return -1

for _ in range(5):
    robots = []
    board = []
    idxr = 0
    while True:
        row = input()
        if row == "": break
        board.append(row)
        for idxc in range(len(row)):
            if row[idxc] == "@":
                robots.append((idxr, idxc))
        idxr += 1
    ans = 0
    for coord in robots:
        dist = BFS(board, coord)
        ans += dist

    ANS *= ans

print(ANS)