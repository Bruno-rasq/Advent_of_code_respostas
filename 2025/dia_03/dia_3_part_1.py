ans = 0

while True:
    try:
        bank = input()
        maxvalue = 0

        for i in range(len(bank)):
            for j in  range(i + 1, len(bank)):
                val = bank[i] + bank[j]
                maxvalue = max(maxvalue, int(val))

        ans += maxvalue

    except: break

print(ans) # 17524.