#ifndef SOLVER_H
#define SOLVER_H

#include "Sudoku.h"
#include <array>
#include <cstddef>

class Solver{
private:
    bool rowChecker(const Sudoku& sudoku, int number, std::size_t position);
    bool columnChecker(const Sudoku& sudoku, int number, std::size_t position);
    bool boxChecker(const Sudoku& sudoku, int number, std::size_t position);

    int tryPlace(const Sudoku& sudoku, std::size_t position);
    bool backtrack(Sudoku& sudoku, const std::array<std::size_t, 81>& emptyArray, std::size_t emptyCount, std::size_t emptyPos);
public:
    bool solve(Sudoku& sudoku);
    bool isSolvable(const Sudoku& sudoku);
};
#endif // SOLVER_H