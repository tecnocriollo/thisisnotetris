#include "Game.h"
#include <iostream>

Game::Game() : 
    window(sf::VideoMode(500, 700), "Tetris Clone"),
    renderer(window),
    state(GameState::PLAYING),
    score(0), level(1), linesCleared(0)
{
    window.setFramerateLimit(60);
    audioManager.loadAudio();
    resetGame();
}

void Game::run() {
    while (window.isOpen()) {
        handleInput();
        update();
        render();
    }
}

void Game::handleInput() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        
        if (event.type == sf::Event::KeyPressed) {
            if (state == GameState::PLAYING) {
                switch (event.key.code) {
                    case sf::Keyboard::A: {
                        Tetromino testPiece = currentPiece;
                        testPiece.moveLeft();
                        if (canMovePiece(testPiece)) {
                            currentPiece.moveLeft();
                        }
                        break;
                    }
                    case sf::Keyboard::D: {
                        Tetromino testPiece = currentPiece;
                        testPiece.moveRight();
                        if (canMovePiece(testPiece)) {
                            currentPiece.moveRight();
                        }
                        break;
                    }
                    case sf::Keyboard::S: {
                        Tetromino testPiece = currentPiece;
                        testPiece.moveDown();
                        if (canMovePiece(testPiece)) {
                            currentPiece.moveDown();
                        }
                        break;
                    }
                    case sf::Keyboard::W: {
                        Tetromino testPiece = currentPiece;
                        testPiece.rotate();
                        if (canMovePiece(testPiece)) {
                            currentPiece.rotate();
                        }
                        break;
                    }
                    case sf::Keyboard::P:
                        state = GameState::PAUSED;
                        break;
                    case sf::Keyboard::Escape:
                        state = GameState::QUIT_CONFIRM;
                        break;
                }
            } else if (state == GameState::PAUSED) {
                if (event.key.code == sf::Keyboard::P) {
                    state = GameState::PLAYING;
                } else if (event.key.code == sf::Keyboard::Escape) {
                    state = GameState::QUIT_CONFIRM;
                }
            } else if (state == GameState::QUIT_CONFIRM) {
                if (event.key.code == sf::Keyboard::Y) {
                    window.close();
                } else if (event.key.code == sf::Keyboard::N || event.key.code == sf::Keyboard::Escape) {
                    state = GameState::PLAYING;
                }
            } else if (state == GameState::GAME_OVER) {
                if (event.key.code == sf::Keyboard::R) {
                    resetGame();
                } else if (event.key.code == sf::Keyboard::Escape) {
                    state = GameState::QUIT_CONFIRM;
                }
            }
            
            // Global restart
            if (event.key.code == sf::Keyboard::R) {
                resetGame();
            }
        }
    }
}

void Game::update() {
    // Always update renderer for particles and animations
    float deltaTime = deltaTimer.restart().asSeconds();
    renderer.update(deltaTime);
    
    if (state != GameState::PLAYING) {
        return;
    }
    
    // Auto drop pieces
    if (dropTimer.getElapsedTime().asSeconds() >= getDropTime()) {
        Tetromino testPiece = currentPiece;
        testPiece.moveDown();
        
        if (canMovePiece(testPiece)) {
            currentPiece.moveDown();
        } else {
            lockPiece();
        }
        
        dropTimer.restart();
    }
}

void Game::render() {
    if (state == GameState::PAUSED) {
        renderer.renderPaused(board, currentPiece, nextPiece, score, level, linesCleared);
        return;
    }
    
    if (state == GameState::QUIT_CONFIRM) {
        renderer.renderQuitConfirm(board, currentPiece, nextPiece, score, level, linesCleared);
        return;
    }
    
    renderer.render(board, currentPiece, nextPiece, score, level, linesCleared);
    
    if (state == GameState::GAME_OVER) {
        // You could overlay a game over message here
    }
}

void Game::resetGame() {
    board.reset();
    currentPiece = Tetromino::getRandomTetromino();
    nextPiece = Tetromino::getRandomTetromino();
    state = GameState::PLAYING;
    score = 0;
    level = 1;
    linesCleared = 0;
    dropTimer.restart();
}

void Game::gameOver() {
    state = GameState::GAME_OVER;
    std::cout << "Game Over! Final Score: " << score << std::endl;
    std::cout << "Press R to restart" << std::endl;
}

bool Game::canMovePiece(const Tetromino& piece) {
    return board.canPlaceTetromino(piece);
}

void Game::lockPiece() {
    board.placeTetromino(currentPiece);
    
    // Play gunshot sound when piece locks
    audioManager.playGunshot();
    
    // Clear completed lines with explosion effect
    std::vector<std::pair<int, std::vector<TetrominoType>>> clearedLines;
    int clearedCount = board.clearFullLines(clearedLines);
    
    if (clearedCount > 0) {
        linesCleared += clearedCount;
        
        // Play headshot sound only for single line clear
        if (clearedCount == 1) {
            audioManager.playExplosion();
        }
        
        // Show flash message for multi-line clears
        if (clearedCount >= 2) {
            renderer.showMultiLineMessage(clearedCount);
            audioManager.playAnnouncement(clearedCount);
        }
        
        // Add explosion effects for each cleared line
        for (const auto& lineInfo : clearedLines) {
            renderer.addLineExplosion(lineInfo.first, lineInfo.second);
        }
        
        // Score calculation (basic Tetris scoring)
        int lineScore = 0;
        switch (clearedCount) {
            case 1: lineScore = 100; break;
            case 2: lineScore = 300; break;
            case 3: lineScore = 500; break;
            case 4: lineScore = 800; break; // Tetris!
        }
        score += lineScore * level;
        
        updateLevel();
    }
    
    // Check game over
    if (board.isGameOver()) {
        gameOver();
        return;
    }
    
    spawnNewPiece();
}

void Game::spawnNewPiece() {
    currentPiece = nextPiece;
    nextPiece = Tetromino::getRandomTetromino();
    
    // Check if the new piece can be placed
    if (!canMovePiece(currentPiece)) {
        gameOver();
    }
}

void Game::updateLevel() {
    level = (linesCleared / 10) + 1;
}

float Game::getDropTime() const {
    // Drop time decreases with level (gets faster)
    float baseTime = 1.0f;
    return std::max(0.1f, baseTime - (level - 1) * 0.1f);
}
