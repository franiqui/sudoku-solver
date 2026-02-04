#include "Solver.h"
#include <iostream>

bool Solver::rowChecker(const Sudoku& sudoku, int number, std::size_t position) {
    std::size_t initialI = Sudoku::rowNumber(position)*9;
    std::size_t finalI = initialI + 9;
    for(std::size_t i = initialI; i < finalI; i++) {
        if (i != position && sudoku.at(i) == number) {
            return false;
        }
    }
    return true;
}

bool Solver::columnChecker(const Sudoku& sudoku, int number, std::size_t position) {
    std::size_t initialI = Sudoku::columnNumber(position);
    for (std::size_t i = initialI; i < 81; i+= 9) {
        if (i != position && sudoku.at(i) == number) {
            return false;
        }
    }
    return true;
}

bool Solver::boxChecker(const Sudoku& sudoku, int number, std::size_t position) {
    std::size_t row = position / 9;
    std::size_t column = position % 9;

    std::size_t initialRow = (row / 3) * 3;
    std::size_t initialColumn = (column / 3) * 3;

    for (std::size_t dr = 0; dr < 3; dr++) {
        for (std::size_t dc = 0; dc < 3; dc++) {
            std::size_t i = (initialRow + dr) * 9 + (initialColumn + dc);
            if (i != position && sudoku.at(i) == number) {
                return false;
            }
        }
    }
    return true;
}

int Solver::tryPlace(const Sudoku& sudoku, std::size_t position) {
    for (int i = sudoku.at(position) + 1; i <= 9; i++){
        if (rowChecker(sudoku, i, position) && columnChecker(sudoku, i, position) && boxChecker(sudoku, i, position)) {
            return i;
        }
    }
    return 0;
}

bool Solver::backtrack(Sudoku& sudoku, const std::array<std::size_t, 81>& emptyArray, std::size_t emptyCount, std::size_t emptyPos) {
    // All empty cells completed: FINISHED
    if (emptyPos == emptyCount) {
        return true;
    }
    std::size_t sudokuPosition = emptyArray[emptyPos];
    while (true) {
        sudoku.setAt(sudokuPosition, tryPlace(sudoku, sudokuPosition));
        if (sudoku.at(sudokuPosition) == 0) {
            return false;
        }
        if (backtrack(sudoku, emptyArray, emptyCount, emptyPos + 1)) {
            return true;
        }
    } 
}

bool Solver::solve(Sudoku& sudoku) {
    auto [emptyArray, emptyCount] = sudoku.emptyPositions();
    return backtrack(sudoku, emptyArray, emptyCount, 0);
}

bool Solver::isSolvable(const Sudoku& sudoku) {
    Sudoku copy = sudoku;
    return solve(copy);
}


