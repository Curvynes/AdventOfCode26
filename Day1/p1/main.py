from collections import Counter

with open("C:\\AdventOfCode26\\Day1\\list.txt", "r") as file:
    three_biggest_numbers = Counter(line.strip() for line in file).most_common(3)

total = 1
for number, _ in three_biggest_numbers:
    total *= int(number)

print(total)
