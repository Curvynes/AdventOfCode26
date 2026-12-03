file = open("C:\\AdventOfCode26\\Day2\\route.txt", "r")
instructions = file.readline().strip()
file.close()

colors = "roygbv"

remaining = {color: instructions.count(color) for color in colors}
position = 0
distance = 0

while sum(remaining.values()) > 0:
    best_color = None
    best_steps = 0

    for color in colors:
        if remaining[color] > 0:
            target = colors.index(color)
            steps = (target - position) % len(colors)

            if steps == 0:
                steps = len(colors)

            if steps > best_steps:
                best_color = color
                best_steps = steps
    distance += best_steps
    position = colors.index(best_color)
    remaining[best_color] -= 1
print(distance)
