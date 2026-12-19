trash, send = input().split(" ")
trash, trash, password_start = input().split(" ")
trash, trash, password_length = input().split(" ")

password_start = int(password_start)
password_length = int(password_length)
password = send
length = 1
pointer_left = 0
pointer_right = 0

while len(password) < (password_start + password_length):
    for i in range(pointer_right, pointer_left - 1, -1):
        password += password[i]

    length += 1
    pointer_left += 1
    pointer_right = pointer_left - 1 + length

a = password_start - 1
b = a + password_length
print(password[a:b])
