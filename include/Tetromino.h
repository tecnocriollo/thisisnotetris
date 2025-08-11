#pragma once
#include <vector>
#include <array>

enum class TetrominoType {
    I, O, T, S, Z, J, L, NONE
};

class Tetromino {
public:
    Tetromino(TetrominoType type = TetrominoType::NONE);
    
    void rotate();
    void moveLeft();
    void moveRight();
    void moveDown();
    
    int getX() const { return x; }
    int getY() const { return y; }
    TetrominoType getType() const { return type; }
    
    const std::vector<std::vector<int>>& getShape() const { return shape; }
    
    void setPosition(int newX, int newY) { x = newX; y = newY; }
    
    static Tetromino getRandomTetromino();
    
private:
    TetrominoType type;
    std::vector<std::vector<int>> shape;
    int x, y;
    int rotation;
    
    void initializeShape();
    std::vector<std::vector<int>> rotateMatrix(const std::vector<std::vector<int>>& matrix);
    
    static const std::array<std::vector<std::vector<int>>, 7> SHAPES;
};
