# Sudoku - C++ OOP

Team project for the OOP course. My part is the solver and the
puzzle generator.

## My part
- Backtracking solver with candidate checking (row, column, box)
- Counts solutions to make sure a puzzle has exactly one answer
- Generator fills a full board, then removes cells one by one,
  keeping the puzzle unique (easy 38, medium 48, hard 55 removed)

## Run
```
g++ -std=c++17 solver.cpp -o sudoku
./sudoku
```
