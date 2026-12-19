ans = 0

id_fresh_ingredients = []

while True:
    id_intervel = input()

    if id_intervel == "": break

    left, right = [int(x) for x in id_intervel.split("-")]
    id_fresh_ingredients.append([left, right])

while True:
    try:
        req = int(input())

        for interval in id_fresh_ingredients:
            left, right = interval

            if left <= req <= right:
                ans += 1
                break
    except: break 

print(ans) # 615.