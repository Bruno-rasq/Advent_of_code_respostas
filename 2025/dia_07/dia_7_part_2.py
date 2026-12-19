from collections import defaultdict

init_row = input().strip()

timelines = defaultdict(int)
timelines[init_row.index("S")] = 1

while True:
    try:
        input() # linha que não influencia na resposta
        row = input().strip()
    except:
        break


    next_timelines = defaultdict(int)
    for column, count in timelines.items():
        if row[column] == "^":
            next_timelines[column - 1] += count
            next_timelines[column + 1] += count
        else:
            next_timelines[column] += count
    timelines = next_timelines

print(sum(timelines.values())) # 80158285728929.