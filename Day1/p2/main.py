from collections import Counter
from math import prod

n = 3
with open("C:\\AdventOfCode26\\Day1\\list.txt", "r") as file:
    counts = Counter(int(line) for line in file)

least_common_numbers = counts.most_common()[:-n - 1:-1]
print(prod(number for number, _ in least_common_numbers))
