package main

import (
	"fmt"
	"os"
)

func readFile(fileName string) []uint8 {
	data, err := os.ReadFile(fileName)
	if err != nil {
		panic(err)
	}

	return data
}

func matrixBuilder(data []uint8) [][]uint8 {
	var matrix [][]uint8
	var row []uint8

	for _, b := range data {
		switch b {
		case 10:
			matrix = append(matrix, row)
			row = nil
		case 13:
		default:
			row = append(row, b)
		}
	}

	if len(row) > 0 {
		matrix = append(matrix, row)
	}

	return matrix
}

func squareChecker(matrix [][]uint8) int {
    if len(matrix) == 0 {
        return 0
    }

    height := len(matrix)
    width := len(matrix[0])
    count := 0
    var tree [][]int

    for row := range height {
        for col := range width {
            if matrix[row][col] == '#' {
                tree = append(tree, []int{row, col})
            }
        }
    }

    for i := 0; i < len(tree); i++ {
        for j := i + 1; j < len(tree); j++ {
            row1, col1 := tree[i][0], tree[i][1]
            row2, col2 := tree[j][0], tree[j][1]

            rowDiff := row2 - row1
            colDiff := col2 - col1

            for direction := -1; direction <= 1; direction += 2 { 
				otherRow1 := row1 - direction*colDiff
                otherCol1 := col1 + direction*rowDiff
                otherRow2 := row2 - direction*colDiff
                otherCol2 := col2 + direction*rowDiff

                if otherRow1 < 0 || otherRow1 >= height ||
                    otherCol1 < 0 || otherCol1 >= width ||
                    otherRow2 < 0 || otherRow2 >= height ||
                    otherCol2 < 0 || otherCol2 >= width {
                    continue
                }

                if matrix[otherRow1][otherCol1] == '#' && matrix[otherRow2][otherCol2] == '#' {
                    count++
                }
            }
        }
    }
    return count / 4
}

func main() {
	fileName := os.Args[1]
	matrix := matrixBuilder(readFile(fileName))
	fmt.Print(squareChecker(matrix))
}
