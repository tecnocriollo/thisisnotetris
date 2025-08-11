#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include "Board.h"
#include "Tetromino.h"

struct Particle {
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;
    float maxLifetime;
    float size;
};

struct FlashMessage {
    std::string text;
    float lifetime;
    float maxLifetime;
    sf::Color color;
    float scale;
    bool isAnimating;
};

class GameRenderer {
public:
    GameRenderer(sf::RenderWindow& window);
    
    void render(const Board& board, const Tetromino& currentPiece, 
                const Tetromino& nextPiece, int score, int level, int lines);
    void renderPaused(const Board& board, const Tetromino& currentPiece, 
                     const Tetromino& nextPiece, int score, int level, int lines);
    void renderQuitConfirm(const Board& board, const Tetromino& currentPiece, 
                          const Tetromino& nextPiece, int score, int level, int lines);
    
    void update(float deltaTime);
    void addLineExplosion(int lineY, const std::vector<TetrominoType>& lineColors);
    void showMultiLineMessage(int linesCleared);
    
    sf::Color getTetrominoColor(TetrominoType type) const;
    
private:
    sf::RenderWindow& window;
    sf::Font font;
    std::vector<Particle> particles;
    FlashMessage flashMessage;
    std::mt19937 rng;
    
    static const int CELL_SIZE = 30;
    static const int BOARD_OFFSET_X = 50;
    static const int BOARD_OFFSET_Y = 50;
    
    void drawBoard(const Board& board);
    void drawTetromino(const Tetromino& tetromino, int offsetX = 0, int offsetY = 0);
    void drawNextPiece(const Tetromino& nextPiece);
    void drawUI(int score, int level, int lines);
    void drawCell(int x, int y, TetrominoType type);
    void drawParticles();
    void drawFlashMessage();
    void drawPauseOverlay();
    void drawQuitConfirmOverlay();
};
