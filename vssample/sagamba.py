in_str = input("enter the word you want")
upper_count = 0
lower_count = 0
for char in in_str:
    if char.isupper():
        upper_count += 1
    elif char.islower():
        lower_count += 1

print(upper_count)
print(lower_count)