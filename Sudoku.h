#ifndef SUDOKU_H
#define SUDOKU_H

#include <array>
#include <string>
#include <cstddef>
#include <utility>

class Sudoku {
private:
    std::array<int,81> sudoku_{};
public:
    Sudoku() = default;

    void fromString(const std::string& stringSudoku);

    explicit Sudoku(const std::string& stringSudoku) {
        fromString(stringSudoku);
    }

    int at(std::size_t position) const;
    void setAt(std::size_t position, int number);

    static int rowNumber(std::size_t position);
    static int columnNumber(std::size_t position);
    static int boxNumber(std::size_t position);

    std::pair<std::array<std::size_t,81>, std::size_t> emptyPositions() const;

    void print() const;
};
#endif //SUDOKU_H