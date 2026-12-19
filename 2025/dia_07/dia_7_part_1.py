init_row = [str(c) for c in input().strip()]
flash_columns = [False] * len(init_row)
init_flash = init_row.index("S")
flash_columns[init_flash] = True
ans = 0

while True:
    try:
        row = [str(c) for c in input().strip()]
        next_flash_columns = [False] * len(row)

        for column, flash in enumerate(flash_columns):
            if flash:
                if row[column] == "^":
                    next_flash_columns[column - 1] = True
                    next_flash_columns[column + 1] = True
                    ans += 1
                else:
                    next_flash_columns[column] = True

        flash_columns = next_flash_columns
    except:
        break

print(ans)