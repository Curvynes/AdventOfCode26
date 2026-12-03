from collections import Counter

n = 3
file = open("C:\\AdventOfCode26\\Day1\\list.txt", "r")
line = file.readline()
numbers = []
total = 1
while line:
    line = file.readline()
    for line in file:
        numbers.append(line.strip())
file.close()

three_smallest_numbers = Counter(numbers).most_common()[: -n - 1 : -1]
print(three_smallest_numbers)
prepped_list = [
    i for number in three_smallest_numbers for i in number if isinstance(i, str)
]

for i in prepped_list:
    total = total * int(i)
print(total)
