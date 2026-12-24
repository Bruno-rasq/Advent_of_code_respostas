data = input()
ans = 0

for index in range(len(data)):
    digit = data[index]
    next = data[(index + 1) % len(data)]
    if digit == next:
        ans += int(digit)

print(ans) # 1177