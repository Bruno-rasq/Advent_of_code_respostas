
intervals = [x for x in input().split(",")]

ans = 0

for interval in intervals:
    left, right = [int(x) for x in interval.split("-")]

    for curr in range(left, right + 1):
        curr_str = str(curr)

        for size in range(1, len(curr_str) // 2 + 1):
            if len(curr_str) % size == 0:
                n = curr_str[:size]
                repetitions = len(curr_str) // size

                if n * repetitions == curr_str:
                    ans += curr
                    break

print(ans) # 30962646823.