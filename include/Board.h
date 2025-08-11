#pragma once
#include "Tetromino.h"
#include <vector>

class Board {
public:
    static const int WIDTH = 10;
    static const int HEIGHT = 20;
    
    Board();
    
    bool canPlaceTetromino(const Tetromino& tetromino) const;
    void placeTetromino(const Tetromino& tetromino);
    int clearFullLines();
    int clearFullLines(std::vector<std::pair<int, std::vector<TetrominoType>>>& clearedLines);
    bool isGameOver() const;
    
    TetrominoType getCell(int x, int y) const;
    void reset();
    
private:
    std::vector<std::vector<TetrominoType>> board;
    
    bool isLineComplete(int line) const;
    void clearLine(int line);
    void dropLinesAbove(int clearedLine);
};
