COMPONENTS_CONNECTIONS = {
    'F': (False, True, True, False),
    'L': (True, True, False, False),
    '7': (False, False, True, True),
    'J': (True, False, False, True),
    '-': (False, True, False, True),
    '|': (True, False, True, False),
    '#': (False, False, False, False),
    '.': (True, True, True, True),
}

COMPONENTS = {
    "0110": "F",
    "0011": "7",
    "1100": "L",
    "1001": "J",
    "1010": "|",
    "0101": "-"
}

DELTA = [(-1, 0), (0, 1), (1, 0), (0, -1)]


class Node:
    def __init__(self, component, prev, i, j):
        self.component = component
        self.prev = prev
        self.nexts = []
        self.coord = (i, j)
        self.complete = False


# Consulta o estado atual da celula na ramificacao
def GET_CELL(node, mother_board, i, j):

    while node is not None:

        if node.coord == (i, j):
            return node.component

        node = node.prev

    return mother_board[i][j]


def GET_COMPONENT(mother_board, node, i, j):

    required = [None] * 4

    # Descobre as restricoes de cada direcao
    for d in range(4):

        x = i + DELTA[d][0]
        y = j + DELTA[d][1]

        if not (0 <= x < len(mother_board) and 0 <= y < len(mother_board[0])):
            required[d] = False
            continue

        cell = GET_CELL(node, mother_board, x, y)

        if cell == ".":
            continue

        # Consulta a direcao oposta do vizinho
        required[d] = COMPONENTS_CONNECTIONS[cell][(d + 2) % 4]

    # Testa os seis componentes
    possibilities = []

    for component_id, component in COMPONENTS.items():

        valid = True

        for d in range(4):

            if required[d] is not None:
                if (component_id[d] == "1") != required[d]:
                    valid = False
                    break

        if valid:
            possibilities.append(component)

    return possibilities


# Constroi a arvore de possibilidades
def BUILD_TREE(node, pendents, level, mother_board):

    # Todas as coordenadas foram preenchidas
    if level == len(pendents):
        node.complete = True
        return

    # Coordenada atual
    i, j = pendents[level]

    # Busca possibilidades considerando o estado da ramificacao
    possibilities = GET_COMPONENT(
        mother_board,
        node,
        i,
        j
    )

    # Cria uma ramificacao para cada componente valido
    for component in possibilities:

        child = Node(component, node, i, j)

        node.nexts.append(child)

        # Explora a proxima coordenada
        BUILD_TREE(
            child,
            pendents,
            level + 1,
            mother_board
        )


# Procura uma solucao completa na arvore
def FIND_SOLUTION(node):

    if node.complete:
        return node

    for child in node.nexts:

        result = FIND_SOLUTION(child)

        if result is not None:
            return result

    return None


# Recupera as escolhas da solucao
def GET_PATH(node):

    path = []

    while node.prev is not None:

        path.append((node.coord, node.component))
        node = node.prev

    return path[::-1]


mother_board = []

while True:
    try:
        line = input()
        if not line:
            break

        mother_board.append(list(line))

    except EOFError:
        break


pendents = []

for i in range(len(mother_board)):
    for j in range(len(mother_board[0])):

        if mother_board[i][j] == ".":
            pendents.append((i, j))


# Inicializa a arvore
root = Node(None, None, -1, -1)


# Constroi todas as ramificacoes
BUILD_TREE(
    root,
    pendents,
    0,
    mother_board
)


# Busca uma solucao
solution = FIND_SOLUTION(root)


# Resultado
if solution is not None:

    result_board = [line[:] for line in mother_board]

    for (i, j), component in GET_PATH(solution):
        result_board[i][j] = component

    for line in result_board:
        print("".join(line))

else:
    print("Nenhuma solucao encontrada.")