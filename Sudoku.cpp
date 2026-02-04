#include "Sudoku.h"
#include <stdexcept>
#include <iostream>

void Sudoku::fromString(const std::string& stringSudoku) {
    std::size_t length = stringSudoku.size();
    if (length != 81) {
        throw std::invalid_argument("Sudoku string must contain exactly 81 characters");
    }
    for(std::size_t i = 0; i < length; i++) {
        if (stringSudoku[i] < '0' || stringSudoku[i] > '9') {
            throw std::invalid_argument("Sudoku string contains invalid character");
        }
        sudoku_[i] = stringSudoku[i] - '0';
    }
}

int Sudoku::at(std::size_t position) const {
    return sudoku_[position];
}

void Sudoku::setAt(std::size_t position, int number) {
    sudoku_[position] = number;
}

int Sudoku::rowNumber(std::size_t position) {
    return static_cast<int>(position / 9);
}

int Sudoku::columnNumber(std::size_t position) {
    return static_cast<int>(position % 9);
}

int Sudoku::boxNumber(std::size_t position) {
    return (rowNumber(position) / 3) * 3 + columnNumber(position) / 3;
}

std::pair<std::array<std::size_t,81>, std::size_t> Sudoku::emptyPositions() const {
    std::array<std::size_t, 81> emptyPos = {};
    std::size_t count = 0;
    for (std::size_t i = 0; i < sudoku_.size(); i++) {
        if (sudoku_[i] == 0) {
            emptyPos[count] = i;
            count++;
        }
    }
    return {emptyPos, count};
}

void Sudoku::print() const {
    for (int row = 0; row < 9; row++) {
        if (row % 3 == 0) {
            std::cout << "+-------+-------+-------+\n";
        }

        for (int column = 0; column < 9; column++) {
            if (column % 3 == 0) {
                std::cout << "| ";
            }
            int value = sudoku_[row * 9 + column];
            std::cout << (value == 0 ? '.' : char('0' + value)) << ' ';
        }
        std::cout << "|\n";
    }
    std::cout << "+-------+-------+-------+\n";
}