ans = 0

while True:
    try:
        
        bank = input()
        out = ""
        left = 0
        right = len(bank) - 11

        while len(out) < 12:
            window = bank[left:right]
            maxvalue = max(window)

            left += bank.index(maxvalue) + 1
            right += 1
            out += maxvalue

        ans += int(out)
    except: 
        break

print(ans) #173848577117276