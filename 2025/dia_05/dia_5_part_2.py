intervals = []
while True:
    id_intervel = input()
    if id_intervel == "": break
    left, right = [int(x) for x in id_intervel.split("-")]
    intervals.append([left, right])


intervals.sort(key=lambda x: x[0])


set_intervals = []
set_intervals.append(intervals[0])
for next_interval in intervals[1:]:
    ca, cb = set_intervals[-1]
    na, nb = next_interval
    if na > cb:
        set_intervals.append(next_interval)
    else:
        set_intervals[-1][1] = max(cb, nb)
        

ans = 0
for interval in set_intervals:
    a, b = interval
    diff = (b - a) + 1
    ans += diff

print(ans) # 353716783056994