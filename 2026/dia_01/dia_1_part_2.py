freq = {}

while True:
    try:
        id = int(input())
        if not id in frea:
            freq[id] = 0
        freq[id] += 1

    except: break

## Visualizando as frequencias dos id´s notei que os com maior frequencia
## tem freq maior ou igual a 6, assim como os id´s de menor frequencia estão
## abaixo de 3

ans = 0

for id in freq:
    if freq[id] <= 2:
        ans += id

print(ans)