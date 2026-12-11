#include <SFML/Graphics.hpp>
#include <time.h>
using namespace sf;

const int TILE_SIZE = 54;  // Tile size
const int GRID_SIZE = 8;   // 8x8 grid
Vector2i OFFSET(48, 24);   // Offset for the grid

class Piece {
public:
    int x, y, col, row, kind, match, alpha;

    Piece() : x(0), y(0), col(0), row(0), kind(0), match(0), alpha(255) {}

    void setPosition(int col, int row) {
        this->col = col;
        this->row = row;
        this->x = col * TILE_SIZE;
        this->y = row * TILE_SIZE;
    }
};

class Game {
private:
    RenderWindow app;
    Texture tBackground, tGems;
    Sprite sBackground, sGems;
    Piece grid[GRID_SIZE + 2][GRID_SIZE + 2];  // Grid with padding for boundary checks

    int x0, y0, x, y;  // Mouse positions
    int click;
    bool isSwap, isMoving;

    void swapPieces(Piece &p1, Piece &p2) {
        std::swap(p1.col, p2.col);
        std::swap(p1.row, p2.row);
        std::swap(grid[p1.row][p1.col], grid[p2.row][p2.col]);
    }

    void findMatches() {
        for (int i = 1; i <= GRID_SIZE; i++) {
            for (int j = 1; j <= GRID_SIZE; j++) {
                // Vertical match
                if (grid[i][j].kind == grid[i + 1][j].kind && grid[i][j].kind == grid[i - 1][j].kind) {
                    for (int n = -1; n <= 1; n++) grid[i + n][j].match++;
                }
                // Horizontal match
                if (grid[i][j].kind == grid[i][j + 1].kind && grid[i][j].kind == grid[i][j - 1].kind) {
                    for (int n = -1; n <= 1; n++) grid[i][j + n].match++;
                }
            }
        }
    }

    void movePieces() {
        isMoving = false;
        for (int i = 1; i <= GRID_SIZE; i++) {
            for (int j = 1; j <= GRID_SIZE; j++) {
                Piece &p = grid[i][j];
                int dx = p.x - p.col * TILE_SIZE;
                int dy = p.y - p.row * TILE_SIZE;

                if (dx) p.x -= dx / abs(dx);
                if (dy) p.y -= dy / abs(dy);

                if (dx || dy) isMoving = true;
            }
        }
    }

    void fadeMatchedPieces() {
        for (int i = 1; i <= GRID_SIZE; i++) {
            for (int j = 1; j <= GRID_SIZE; j++) {
                if (grid[i][j].match && grid[i][j].alpha > 10) {
                    grid[i][j].alpha -= 10;
                    isMoving = true;
                }
            }
        }
    }

    void updateGrid() {
        for (int i = GRID_SIZE; i > 0; i--) {
            for (int j = 1; j <= GRID_SIZE; j++) {
                if (grid[i][j].match) {
                    for (int n = i; n > 0; n--) {
                        if (!grid[n][j].match) {
                            swapPieces(grid[n][j], grid[i][j]);
                            break;
                        }
                    }
                }
            }
        }

        for (int j = 1; j <= GRID_SIZE; j++) {
            for (int i = GRID_SIZE, n = 0; i > 0; i--) {
                if (grid[i][j].match) {
                    grid[i][j].kind = rand() % 7;
                    grid[i][j].y = -TILE_SIZE * n++;
                    grid[i][j].match = 0;
                    grid[i][j].alpha = 255;
                }
            }
        }
    }

    void draw() {
        app.draw(sBackground);

        for (int i = 1; i <= GRID_SIZE; i++) {
            for (int j = 1; j <= GRID_SIZE; j++) {
                Piece &p = grid[i][j];
                sGems.setTextureRect(IntRect(p.kind * 49, 0, 49, 49));
                sGems.setColor(Color(255, 255, 255, p.alpha));
                sGems.setPosition(p.x, p.y);
                sGems.move(OFFSET.x - TILE_SIZE, OFFSET.y - TILE_SIZE);
                app.draw(sGems);
            }
        }

        app.display();
    }

public:
    Game() : app(VideoMode(740, 480), "Match-3 Game!"), click(0), isSwap(false), isMoving(false) {
        app.setFramerateLimit(60);
        tBackground.loadFromFile("images/background.png");
        tGems.loadFromFile("images/gems.png");
        sBackground.setTexture(tBackground);
        sGems.setTexture(tGems);

        srand(time(0));

        for (int i = 1; i <= GRID_SIZE; i++) {
            for (int j = 1; j <= GRID_SIZE; j++) {
                grid[i][j].kind = rand() % 7;
                grid[i][j].setPosition(j, i);
            }
        }
    }

    void run() {
        while (app.isOpen()) {
            Event e;
            while (app.pollEvent(e)) {
                if (e.type == Event::Closed) {
                    app.close();
                }

                if (e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
                    if (!isSwap && !isMoving) click++;
                    Vector2i pos = Mouse::getPosition(app) - OFFSET;

                    if (click == 1) {
                        x0 = pos.x / TILE_SIZE + 1;
                        y0 = pos.y / TILE_SIZE + 1;
                    } else if (click == 2) {
                        x = pos.x / TILE_SIZE + 1;
                        y = pos.y / TILE_SIZE + 1;
                        if (abs(x - x0) + abs(y - y0) == 1) {
                            swapPieces(grid[y0][x0], grid[y][x]);
                            isSwap = true;
                            click = 0;
                        } else {
                            click = 1;
                        }
                    }
                }
            }

            findMatches();
            movePieces();
            fadeMatchedPieces();

            if (!isMoving) {
                updateGrid();
                isSwap = false;
            }

            draw();
        }
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}
