#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"
#include "Tetromino.h"
#include "GameRenderer.h"
#include "AudioManager.h"

enum class GameState {
    PLAYING,
    GAME_OVER,
    PAUSED,
    QUIT_CONFIRM
};

class Game {
public:
    Game();
    void run();
    
private:
    sf::RenderWindow window;
    Board board;
    Tetromino currentPiece;
    Tetromino nextPiece;
    GameRenderer renderer;
    AudioManager audioManager;
    
    GameState state;
    sf::Clock dropTimer;
    sf::Clock inputTimer;
    sf::Clock deltaTimer;
    
    int score;
    int level;
    int linesCleared;
    float dropTime;
    
    void handleInput();
    void update();
    void render();
    void resetGame();
    void gameOver();
    
    bool canMovePiece(const Tetromino& piece);
    void lockPiece();
    void spawnNewPiece();
    void updateLevel();
    float getDropTime() const;
};
