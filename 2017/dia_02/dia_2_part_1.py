ans = 0

while True:
    try:
        nums = [int(x) for x in input().split()]
        __min = min(nums)
        __max = max(nums)

        ans += (__max - __min)
    except:
        break

print(ans) # 32121