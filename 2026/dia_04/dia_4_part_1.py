"""
    o??v???y

    o
    ?
    ?
    v -> com 1 nao funciona

    o ?
    ? v
    ? ?
    ? y -. com 2 nao deu

    o ? ?
    v ? ? -> com 3 nao deu

    o ? ? v
    ? ? ? y -> com 4 nao deu

    o ? ? v ?
    ? ? y       -> com 5 dá (o?yv?)
    
"""

answer = 0

def get_min_length_to_mod(data):

    for length in range(1, len(data) + 1):
        pattern = {}
        valid = True

        for i in range(len(data)):
            pos = i % length
            char = data[i]

            if char == "?":
                continue

            if pos in  pattern and pattern[pos] != char:
                valid = False
                break

            pattern[pos] = char

        if valid:
            return length

    return 1

while True:
    try:
        data = input()
        answer += get_min_length_to_mod(data)
    except: break

print(answer)