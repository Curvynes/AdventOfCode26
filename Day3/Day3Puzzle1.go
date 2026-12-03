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

    for row := 0; row < height; row++ {
        for col := 0; col < width; col++ {
            if matrix[row][col] != '#' {
                continue
            }

            for side := 1; row+side < height && col+side < width; side++ {
                if matrix[row][col+side] == '#' && matrix[row+side][col] == '#' && matrix[row+side][col+side] == '#' {
                	count++
                }
            }
        }
    }

    return count
}

func main() {
	fileName := os.Args[1]
	matrix := matrixBuilder(readFile(fileName))
	fmt.Print(squareChecker(matrix))
}