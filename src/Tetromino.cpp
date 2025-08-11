#include "Tetromino.h"
#include <random>
#include <ctime>

const std::array<std::vector<std::vector<int>>, 7> Tetromino::SHAPES = {{
    // I piece
    {{1,1,1,1}},
    
    // O piece
    {{1,1},
     {1,1}},
    
    // T piece
    {{0,1,0},
     {1,1,1}},
    
    // S piece
    {{0,1,1},
     {1,1,0}},
    
    // Z piece
    {{1,1,0},
     {0,1,1}},
    
    // J piece
    {{1,0,0},
     {1,1,1}},
    
    // L piece
    {{0,0,1},
     {1,1,1}}
}};

Tetromino::Tetromino(TetrominoType type) : type(type), x(4), y(0), rotation(0) {
    initializeShape();
}

void Tetromino::initializeShape() {
    if (type == TetrominoType::NONE) {
        shape = {{0}};
        return;
    }
    
    int index = static_cast<int>(type);
    shape = SHAPES[index];
}

void Tetromino::rotate() {
    if (type == TetrominoType::O || type == TetrominoType::NONE) {
        return; // O piece doesn't need rotation
    }
    
    shape = rotateMatrix(shape);
    rotation = (rotation + 1) % 4;
}

std::vector<std::vector<int>> Tetromino::rotateMatrix(const std::vector<std::vector<int>>& matrix) {
    int rows = matrix.size();
    int cols = matrix[0].size();
    
    std::vector<std::vector<int>> rotated(cols, std::vector<int>(rows));
    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            rotated[j][rows - 1 - i] = matrix[i][j];
        }
    }
    
    return rotated;
}

void Tetromino::moveLeft() {
    x--;
}

void Tetromino::moveRight() {
    x++;
}

void Tetromino::moveDown() {
    y++;
}

Tetromino Tetromino::getRandomTetromino() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dis(0, 6);
    
    TetrominoType randomType = static_cast<TetrominoType>(dis(gen));
    return Tetromino(randomType);
}
