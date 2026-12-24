def GET_INT_DIV(nums):
    for i in range(len(nums)):
        for j in range(i + 1, len(nums)):
            if nums[j] % nums[i] == 0:
                return nums[j] // nums[i]

    return 0


ans = 0

while True:
    try:
        nums = [ int(x) for x in input().split()]
        nums.sort()
        ans += GET_INT_DIV(nums)
    except:
        break

print(ans) # 197.