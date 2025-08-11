#include "GameRenderer.h"
#include <iostream>

GameRenderer::GameRenderer(sf::RenderWindow& window) : window(window), rng(std::random_device{}()) {
    // Initialize flash message
    flashMessage.isAnimating = false;
    flashMessage.lifetime = 0.0f;
    // Try to load a font - you might need to adjust the path
    if (!font.loadFromFile("/usr/share/fonts/adwaita-sans-fonts/AdwaitaSans-Regular.ttf")) {
        // Fallback: try different common font paths
        if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf") &&
            !font.loadFromFile("/System/Library/Fonts/Arial.ttf") &&
            !font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf") &&
            !font.loadFromFile("/usr/share/fonts/TTF/arial.ttf")) {
            std::cout << "Warning: Could not load font. Text might not display correctly." << std::endl;
        }
    }
}

void GameRenderer::render(const Board& board, const Tetromino& currentPiece,
                         const Tetromino& nextPiece, int score, int level, int lines) {
    window.clear(sf::Color::Black);
    
    drawBoard(board);
    drawTetromino(currentPiece);
    drawNextPiece(nextPiece);
    drawUI(score, level, lines);
    drawParticles();
    drawFlashMessage();
    
    window.display();
}

void GameRenderer::renderPaused(const Board& board, const Tetromino& currentPiece,
                                const Tetromino& nextPiece, int score, int level, int lines) {
    window.clear(sf::Color::Black);
    
    drawBoard(board);
    drawTetromino(currentPiece);
    drawNextPiece(nextPiece);
    drawUI(score, level, lines);
    drawParticles();
    drawFlashMessage();
    drawPauseOverlay();
    
    window.display();
}

void GameRenderer::renderQuitConfirm(const Board& board, const Tetromino& currentPiece,
                                     const Tetromino& nextPiece, int score, int level, int lines) {
    window.clear(sf::Color::Black);
    
    drawBoard(board);
    drawTetromino(currentPiece);
    drawNextPiece(nextPiece);
    drawUI(score, level, lines);
    drawParticles();
    drawFlashMessage();
    drawQuitConfirmOverlay();
    
    window.display();
}

void GameRenderer::drawBoard(const Board& board) {
    // Draw board border
    sf::RectangleShape border(sf::Vector2f(Board::WIDTH * CELL_SIZE + 2, Board::HEIGHT * CELL_SIZE + 2));
    border.setPosition(BOARD_OFFSET_X - 1, BOARD_OFFSET_Y - 1);
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineColor(sf::Color::White);
    border.setOutlineThickness(2);
    window.draw(border);
    
    // Draw board cells
    for (int y = 0; y < Board::HEIGHT; ++y) {
        for (int x = 0; x < Board::WIDTH; ++x) {
            TetrominoType cellType = board.getCell(x, y);
            if (cellType != TetrominoType::NONE) {
                drawCell(x, y, cellType);
            }
        }
    }
}

void GameRenderer::drawTetromino(const Tetromino& tetromino, int offsetX, int offsetY) {
    const auto& shape = tetromino.getShape();
    int pieceX = tetromino.getX();
    int pieceY = tetromino.getY();
    
    for (int y = 0; y < shape.size(); ++y) {
        for (int x = 0; x < shape[y].size(); ++x) {
            if (shape[y][x] == 1) {
                int drawX = pieceX + x + offsetX;
                int drawY = pieceY + y + offsetY;
                
                if (drawY >= 0) { // Only draw visible parts
                    drawCell(drawX, drawY, tetromino.getType());
                }
            }
        }
    }
}

void GameRenderer::drawNextPiece(const Tetromino& nextPiece) {
    // Draw next piece preview
    sf::Text nextText("NEXT:", font, 20);
    nextText.setFillColor(sf::Color::White);
    nextText.setPosition(Board::WIDTH * CELL_SIZE + BOARD_OFFSET_X + 20, BOARD_OFFSET_Y);
    window.draw(nextText);
    
    const auto& shape = nextPiece.getShape();
    for (int y = 0; y < shape.size(); ++y) {
        for (int x = 0; x < shape[y].size(); ++x) {
            if (shape[y][x] == 1) {
                sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
                cell.setPosition(
                    Board::WIDTH * CELL_SIZE + BOARD_OFFSET_X + 20 + x * CELL_SIZE,
                    BOARD_OFFSET_Y + 40 + y * CELL_SIZE
                );
                cell.setFillColor(getTetrominoColor(nextPiece.getType()));
                cell.setOutlineColor(sf::Color::Black);
                cell.setOutlineThickness(1);
                window.draw(cell);
            }
        }
    }
}

void GameRenderer::drawUI(int score, int level, int lines) {
    sf::Text scoreText("Score: " + std::to_string(score), font, 20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(Board::WIDTH * CELL_SIZE + BOARD_OFFSET_X + 20, BOARD_OFFSET_Y + 150);
    window.draw(scoreText);
    
    sf::Text levelText("Level: " + std::to_string(level), font, 20);
    levelText.setFillColor(sf::Color::White);
    levelText.setPosition(Board::WIDTH * CELL_SIZE + BOARD_OFFSET_X + 20, BOARD_OFFSET_Y + 180);
    window.draw(levelText);
    
    sf::Text linesText("Lines: " + std::to_string(lines), font, 20);
    linesText.setFillColor(sf::Color::White);
    linesText.setPosition(Board::WIDTH * CELL_SIZE + BOARD_OFFSET_X + 20, BOARD_OFFSET_Y + 210);
    window.draw(linesText);
    
    sf::Text controlsText("Controls:\nA/D - Move\nS - Drop\nW - Rotate\nR - Restart\nP - Pause", font, 16);
    controlsText.setFillColor(sf::Color::White);
    controlsText.setPosition(Board::WIDTH * CELL_SIZE + BOARD_OFFSET_X + 20, BOARD_OFFSET_Y + 260);
    window.draw(controlsText);
}

void GameRenderer::drawCell(int x, int y, TetrominoType type) {
    sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
    cell.setPosition(BOARD_OFFSET_X + x * CELL_SIZE, BOARD_OFFSET_Y + y * CELL_SIZE);
    cell.setFillColor(getTetrominoColor(type));
    cell.setOutlineColor(sf::Color::Black);
    cell.setOutlineThickness(1);
    window.draw(cell);
}

sf::Color GameRenderer::getTetrominoColor(TetrominoType type) const {
    switch (type) {
        case TetrominoType::I: return sf::Color::Cyan;
        case TetrominoType::O: return sf::Color::Yellow;
        case TetrominoType::T: return sf::Color::Magenta;
        case TetrominoType::S: return sf::Color::Green;
        case TetrominoType::Z: return sf::Color::Red;
        case TetrominoType::J: return sf::Color::Blue;
        case TetrominoType::L: return sf::Color(255, 165, 0); // Orange
        default: return sf::Color::White;
    }
}

void GameRenderer::update(float deltaTime) {
    // Update particles
    for (auto it = particles.begin(); it != particles.end();) {
        it->lifetime -= deltaTime;
        if (it->lifetime <= 0) {
            it = particles.erase(it);
        } else {
            // Update position
            it->position += it->velocity * deltaTime;
            
            // Apply gravity
            it->velocity.y += 300.0f * deltaTime; // gravity
            
            // Fade out over time
            float alpha = it->lifetime / it->maxLifetime;
            it->color.a = static_cast<sf::Uint8>(255 * alpha);
            
            // Shrink over time
            it->size = 6.0f * alpha;
            
            ++it;
        }
    }
    
    // Update flash message
    if (flashMessage.isAnimating) {
        flashMessage.lifetime -= deltaTime;
        if (flashMessage.lifetime <= 0) {
            flashMessage.isAnimating = false;
        } else {
            // Animation phases: grow -> stay -> shrink
            float progress = 1.0f - (flashMessage.lifetime / flashMessage.maxLifetime);
            
            if (progress < 0.2f) {
                // Growing phase
                float growProgress = progress / 0.2f;
                flashMessage.scale = 0.5f + growProgress * 1.0f; // Scale from 0.5 to 1.5
            } else if (progress < 0.7f) {
                // Stable phase
                flashMessage.scale = 1.5f;
            } else {
                // Shrinking phase
                float shrinkProgress = (progress - 0.7f) / 0.3f;
                flashMessage.scale = 1.5f - shrinkProgress * 0.5f; // Scale from 1.5 to 1.0
            }
            
            // Fade out near the end
            if (progress > 0.8f) {
                float fadeProgress = (progress - 0.8f) / 0.2f;
                sf::Uint8 alpha = static_cast<sf::Uint8>(255 * (1.0f - fadeProgress));
                flashMessage.color.a = alpha;
            }
        }
    }
}

void GameRenderer::addLineExplosion(int lineY, const std::vector<TetrominoType>& lineColors) {
    std::uniform_real_distribution<float> angleDist(0, 2 * 3.14159f);
    std::uniform_real_distribution<float> speedDist(100.0f, 300.0f);
    std::uniform_real_distribution<float> lifeDist(1.0f, 2.0f);
    
    for (int x = 0; x < Board::WIDTH; ++x) {
        if (lineColors[x] != TetrominoType::NONE) {
            sf::Color baseColor = getTetrominoColor(lineColors[x]);
            
            // Create multiple particles per cell
            for (int i = 0; i < 8; ++i) {
                Particle particle;
                
                // Position at cell center with some random offset
                std::uniform_real_distribution<float> offsetDist(-CELL_SIZE/3, CELL_SIZE/3);
                particle.position.x = BOARD_OFFSET_X + x * CELL_SIZE + CELL_SIZE/2 + offsetDist(rng);
                particle.position.y = BOARD_OFFSET_Y + lineY * CELL_SIZE + CELL_SIZE/2 + offsetDist(rng);
                
                // Random velocity
                float angle = angleDist(rng);
                float speed = speedDist(rng);
                particle.velocity.x = std::cos(angle) * speed;
                particle.velocity.y = std::sin(angle) * speed - 100.0f; // bias upward
                
                // Color with some variation
                particle.color = baseColor;
                std::uniform_int_distribution<int> colorVar(-30, 30);
                particle.color.r = std::max(0, std::min(255, (int)particle.color.r + colorVar(rng)));
                particle.color.g = std::max(0, std::min(255, (int)particle.color.g + colorVar(rng)));
                particle.color.b = std::max(0, std::min(255, (int)particle.color.b + colorVar(rng)));
                
                // Lifetime
                particle.maxLifetime = particle.lifetime = lifeDist(rng);
                particle.size = 6.0f;
                
                particles.push_back(particle);
            }
        }
    }
}

void GameRenderer::showMultiLineMessage(int linesCleared) {
    if (linesCleared < 2) return; // Only show for 2+ lines
    
    flashMessage.isAnimating = true;
    flashMessage.maxLifetime = flashMessage.lifetime = 3.0f; // 3 seconds
    flashMessage.scale = 0.5f;
    
    switch (linesCleared) {
        case 2:
            flashMessage.text = "Double Kill!";
            flashMessage.color = sf::Color::Yellow;
            break;
        case 3:
            flashMessage.text = "Triple Kill!";
            flashMessage.color = sf::Color::Magenta;
            break;
        case 4:
            flashMessage.text = "Killing Spree!!!";
            flashMessage.color = sf::Color::Red;
            break;
        default:
            flashMessage.text = "Multi Kill!";
            flashMessage.color = sf::Color::Cyan;
            break;
    }
}

void GameRenderer::drawParticles() {
    for (const auto& particle : particles) {
        sf::CircleShape shape(particle.size/2);
        shape.setPosition(particle.position.x - particle.size/2, particle.position.y - particle.size/2);
        shape.setFillColor(particle.color);
        window.draw(shape);
    }
}

void GameRenderer::drawFlashMessage() {
    if (!flashMessage.isAnimating) return;
    
    // Create the text
    sf::Text text(flashMessage.text, font, static_cast<unsigned int>(48 * flashMessage.scale));
    text.setFillColor(flashMessage.color);
    text.setStyle(sf::Text::Bold);
    
    // Add outline for better visibility
    text.setOutlineThickness(2.0f * flashMessage.scale);
    text.setOutlineColor(sf::Color::Black);
    
    // Center the text in the middle of the game board
    sf::FloatRect textBounds = text.getLocalBounds();
    float centerX = BOARD_OFFSET_X + (Board::WIDTH * CELL_SIZE) / 2.0f;
    float centerY = BOARD_OFFSET_Y + (Board::HEIGHT * CELL_SIZE) / 2.0f; // Middle of the board
    
    text.setPosition(
        centerX - textBounds.width / 2.0f,
        centerY - textBounds.height / 2.0f
    );
    
    // Add a semi-transparent background for better readability
    sf::RectangleShape background;
    background.setSize(sf::Vector2f(textBounds.width + 20, textBounds.height + 20));
    background.setPosition(
        centerX - textBounds.width / 2.0f - 10,
        centerY - textBounds.height / 2.0f - 10
    );
    background.setFillColor(sf::Color(0, 0, 0, 150)); // Semi-transparent black
    
    window.draw(background);
    window.draw(text);
}

void GameRenderer::drawPauseOverlay() {
    // Semi-transparent overlay
    sf::RectangleShape overlay;
    overlay.setSize(sf::Vector2f(Board::WIDTH * CELL_SIZE, Board::HEIGHT * CELL_SIZE));
    overlay.setPosition(BOARD_OFFSET_X, BOARD_OFFSET_Y);
    overlay.setFillColor(sf::Color(0, 0, 0, 128)); // Semi-transparent black
    
    // Pause text
    sf::Text pauseText("PAUSED", font, 64);
    pauseText.setFillColor(sf::Color::White);
    pauseText.setStyle(sf::Text::Bold);
    pauseText.setOutlineThickness(3.0f);
    pauseText.setOutlineColor(sf::Color::Black);
    
    // Center the pause text
    sf::FloatRect textBounds = pauseText.getLocalBounds();
    float centerX = BOARD_OFFSET_X + (Board::WIDTH * CELL_SIZE) / 2.0f;
    float centerY = BOARD_OFFSET_Y + (Board::HEIGHT * CELL_SIZE) / 2.0f;
    
    pauseText.setPosition(
        centerX - textBounds.width / 2.0f,
        centerY - textBounds.height / 2.0f - 30.0f // Slightly above center
    );
    
    // Instructions text
    sf::Text instructionText("Press P to Resume", font, 24);
    instructionText.setFillColor(sf::Color::Yellow);
    instructionText.setStyle(sf::Text::Bold);
    instructionText.setOutlineThickness(1.5f);
    instructionText.setOutlineColor(sf::Color::Black);
    
    sf::FloatRect instrBounds = instructionText.getLocalBounds();
    instructionText.setPosition(
        centerX - instrBounds.width / 2.0f,
        centerY + 30.0f // Below the pause text
    );
    
    window.draw(overlay);
    window.draw(pauseText);
    window.draw(instructionText);
}

void GameRenderer::drawQuitConfirmOverlay() {
    // Semi-transparent overlay
    sf::RectangleShape overlay;
    overlay.setSize(sf::Vector2f(Board::WIDTH * CELL_SIZE, Board::HEIGHT * CELL_SIZE));
    overlay.setPosition(BOARD_OFFSET_X, BOARD_OFFSET_Y);
    overlay.setFillColor(sf::Color(0, 0, 0, 160)); // Darker overlay for more focus
    
    // Main quit question
    sf::Text quitText("Quit Game?", font, 56);
    quitText.setFillColor(sf::Color::Red);
    quitText.setStyle(sf::Text::Bold);
    quitText.setOutlineThickness(3.0f);
    quitText.setOutlineColor(sf::Color::Black);
    
    // Center the quit text
    sf::FloatRect quitBounds = quitText.getLocalBounds();
    float centerX = BOARD_OFFSET_X + (Board::WIDTH * CELL_SIZE) / 2.0f;
    float centerY = BOARD_OFFSET_Y + (Board::HEIGHT * CELL_SIZE) / 2.0f;
    
    quitText.setPosition(
        centerX - quitBounds.width / 2.0f,
        centerY - quitBounds.height / 2.0f - 40.0f // Above center
    );
    
    // Instructions text
    sf::Text instructionText("Y - Yes    N - No", font, 28);
    instructionText.setFillColor(sf::Color::Yellow);
    instructionText.setStyle(sf::Text::Bold);
    instructionText.setOutlineThickness(2.0f);
    instructionText.setOutlineColor(sf::Color::Black);
    
    sf::FloatRect instrBounds = instructionText.getLocalBounds();
    instructionText.setPosition(
        centerX - instrBounds.width / 2.0f,
        centerY + 20.0f // Below the quit text
    );
    
    // Additional help text
    sf::Text helpText("ESC - Cancel", font, 20);
    helpText.setFillColor(sf::Color::Cyan);
    helpText.setStyle(sf::Text::Bold);
    helpText.setOutlineThickness(1.5f);
    helpText.setOutlineColor(sf::Color::Black);
    
    sf::FloatRect helpBounds = helpText.getLocalBounds();
    helpText.setPosition(
        centerX - helpBounds.width / 2.0f,
        centerY + 60.0f // Below the instructions
    );
    
    window.draw(overlay);
    window.draw(quitText);
    window.draw(instructionText);
    window.draw(helpText);
}
