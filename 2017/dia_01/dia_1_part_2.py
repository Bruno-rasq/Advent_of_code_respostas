data = input()
ans = 0
mid = len(data) // 2

for index in range(len(data)):
    digit = data[index]
    next = data[mid % len(data)]
    if digit == next:
        ans += int(digit)
    mid += 1

print(ans) # 1060