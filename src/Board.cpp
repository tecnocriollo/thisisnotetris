#include "Board.h"

Board::Board() {
    reset();
}

void Board::reset() {
    board = std::vector<std::vector<TetrominoType>>(HEIGHT, 
            std::vector<TetrominoType>(WIDTH, TetrominoType::NONE));
}

bool Board::canPlaceTetromino(const Tetromino& tetromino) const {
    const auto& shape = tetromino.getShape();
    int pieceX = tetromino.getX();
    int pieceY = tetromino.getY();
    
    for (int y = 0; y < shape.size(); ++y) {
        for (int x = 0; x < shape[y].size(); ++x) {
            if (shape[y][x] == 1) {
                int boardX = pieceX + x;
                int boardY = pieceY + y;
                
                // Check boundaries
                if (boardX < 0 || boardX >= WIDTH || boardY >= HEIGHT) {
                    return false;
                }
                
                // Check collision with existing pieces (but allow negative Y for spawning)
                if (boardY >= 0 && board[boardY][boardX] != TetrominoType::NONE) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

void Board::placeTetromino(const Tetromino& tetromino) {
    const auto& shape = tetromino.getShape();
    int pieceX = tetromino.getX();
    int pieceY = tetromino.getY();
    
    for (int y = 0; y < shape.size(); ++y) {
        for (int x = 0; x < shape[y].size(); ++x) {
            if (shape[y][x] == 1) {
                int boardX = pieceX + x;
                int boardY = pieceY + y;
                
                if (boardY >= 0 && boardX >= 0 && boardX < WIDTH && boardY < HEIGHT) {
                    board[boardY][boardX] = tetromino.getType();
                }
            }
        }
    }
}

int Board::clearFullLines() {
    std::vector<std::pair<int, std::vector<TetrominoType>>> dummy;
    return clearFullLines(dummy);
}

int Board::clearFullLines(std::vector<std::pair<int, std::vector<TetrominoType>>>& clearedLines) {
    int linesCleared = 0;
    clearedLines.clear();
    
    for (int y = HEIGHT - 1; y >= 0; --y) {
        if (isLineComplete(y)) {
            // Store the line colors before clearing
            std::vector<TetrominoType> lineColors(WIDTH);
            for (int x = 0; x < WIDTH; ++x) {
                lineColors[x] = board[y][x];
            }
            clearedLines.push_back({y, lineColors});
            
            clearLine(y);
            dropLinesAbove(y);
            linesCleared++;
            y++; // Check the same line again since lines dropped down
        }
    }
    
    return linesCleared;
}

bool Board::isLineComplete(int line) const {
    for (int x = 0; x < WIDTH; ++x) {
        if (board[line][x] == TetrominoType::NONE) {
            return false;
        }
    }
    return true;
}

void Board::clearLine(int line) {
    for (int x = 0; x < WIDTH; ++x) {
        board[line][x] = TetrominoType::NONE;
    }
}

void Board::dropLinesAbove(int clearedLine) {
    for (int y = clearedLine; y > 0; --y) {
        for (int x = 0; x < WIDTH; ++x) {
            board[y][x] = board[y - 1][x];
        }
    }
    
    // Clear the top line
    for (int x = 0; x < WIDTH; ++x) {
        board[0][x] = TetrominoType::NONE;
    }
}

bool Board::isGameOver() const {
    // Check if any pieces are placed in the top rows
    for (int x = 0; x < WIDTH; ++x) {
        if (board[0][x] != TetrominoType::NONE || board[1][x] != TetrominoType::NONE) {
            return true;
        }
    }
    return false;
}

TetrominoType Board::getCell(int x, int y) const {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return TetrominoType::NONE;
    }
    return board[y][x];
}
