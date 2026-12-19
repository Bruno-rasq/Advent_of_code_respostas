
intervals = [x for x in input().split(",")]

ans = 0

for interval in intervals:
    left, right = [int(x) for x in interval.split("-")]

    for curr in range(left, right + 1):
        curr_str = str(curr)

        if len(curr_str) % 2 == 0:
            mid = len(curr_str) // 2
            if curr_str[:mid] == curr_str[mid:]:
                ans += curr

print(ans) # 24747430309.