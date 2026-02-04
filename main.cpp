#include "Sudoku.h"
#include "Solver.h"
#include <string>
#include <iostream>

int main() {
    
    const std::string sudokuString = "008030290009000007200008301080500400600000009004007020407100006900000700023040000";
    
    try {
        Sudoku sudoku(sudokuString);
        std::cout << "Initial Sudoku:\n";
        sudoku.print();

        Solver solver;
        
        if (!solver.isSolvable(sudoku)) {
            std::cout << "Sudoku is not solvable\n";
            return 0;
        }

        solver.solve(sudoku);
        std::cout << "\nSolved Sudoku:\n";
        sudoku.print();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}