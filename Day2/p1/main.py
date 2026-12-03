pointer = 0
n = 0
counter = 0
file = open("C:\\AdventOfCode26\\Day2\\route.txt", "r")
instructions = file.readline().strip()
file.close()

file = open("C:\\AdventOfCode26\\Day2\\instructions.txt", "r")
route_pattern = file.readline().strip()
file.close()

route = route_pattern * (len(instructions) + 1)

while n < len(instructions):
    pointer += 1
    counter += 1
    if route[pointer] == instructions[n]:
        n += 1
print(counter)
