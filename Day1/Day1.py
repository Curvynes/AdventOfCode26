from collections import Counter

file = open("C:\\AdventOfCode26\\Day1\\list.txt", "r")
line = file.readline()
numbers = []
total = 1
while line:
    line = file.readline()
    for line in file:
        numbers.append(line.strip())
file.close()

three_biggest_numbers = Counter(numbers).most_common(3)
prepped_list = [
    i for number in three_biggest_numbers for i in number if isinstance(i, str)
]

for i in prepped_list:
    total = total * int(i)
print(total)
