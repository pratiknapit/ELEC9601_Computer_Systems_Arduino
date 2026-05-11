a = [9, 11, 11, 9]
b = [5, 6, 7, 8]
l = 4

x = 0
y = 0
result = 0 # r19
mode = 0
for i in range(4):
    if mode == 0:
        x = a[i] #r17
        y = b[i] #r18

        x = x - y
        result += x;
        if x == 5:
            mode = 1

    else:
        x = a[i]
        y = b[i]
        x = x + y
        result += x
        if x == 4:
            mode = 0;

    print(result)
