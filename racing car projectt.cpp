#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <time.h>

using namespace std;

// Constants
const int SCREEN_WIDTH = 24;
const int SCREEN_HEIGHT = 28;

// --- Abstract Base Class ---
class GameObject {
protected:
    double x, y;
public:
    GameObject(double x, double y) : x(x), y(y) {}
    virtual ~GameObject() {}
    virtual void update(double speed) = 0;
    virtual void draw() = 0;
    double getX() const { return x; }
    double getY() const { return y; }
    void setX(double newX) { x = newX; }
};

// --- Player Car ---
class Player : public GameObject {
public:
    Player() : GameObject(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 6) {}
    void update(double speed) override {
        if (_kbhit()) {
            char key = _getch();
            if ((key == 'a' || key == 'A') && x > 4) x -= 1;
            if ((key == 'd' || key == 'D') && x<SCREEN_WIDTH - 5) x += 1;
        }
    }
    void draw() override {}
};

// --- Enemy Car ---
class Enemy : public GameObject {
public:
    Enemy(int startX) : GameObject(startX, -3) {}
    void update(double speed) override { y += speed; }
    void draw() override {}
    bool isOffScreen() { return y > SCREEN_HEIGHT; }
};

// --- Racing Engine ---
class RacingEngine {
private:
    Player* player;
    vector<Enemy*> enemies;
    int score;
    double gameSpeed;
    bool isRunning;
    int frameCount;
    int lanes[4] = {5, 9, 13, 17};

    void setCursor(int x, int y) {
        COORD c = { (short)x, (short)y };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
    }

public:
    RacingEngine() : score(0), gameSpeed(0.3), isRunning(true), frameCount(0) {
        player = new Player();
        srand(time(0));
    }

    ~RacingEngine() {
        delete player;
        for (auto e : enemies) delete e;
    }

    void spawnEnemy() {
        if (frameCount % 15 == 0) {
            int lane = lanes[rand() % 4];
            enemies.push_back(new Enemy(lane));
        }
    }

    void handleCollisions() {
        for (auto e : enemies) {
            if (abs(e->getX() - player->getX()) < 3 && abs(e->getY() - player->getY()) < 3) {
                isRunning = false;
            }
        }
    }

    void render() {
        setCursor(0, 0); // important: no cls, just move cursor

        vector<string> board(SCREEN_HEIGHT, string(SCREEN_WIDTH, ' '));

        // Road & side obstacles
        for (int i = 0; i < SCREEN_HEIGHT; i++) {
            board[i][0] = (i % 2 == 0) ? 'H' : '|';
            board[i][SCREEN_WIDTH - 1] = (i % 2 == 0) ? 'H' : '|';
            if (rand() % 20 == 0) board[i][1] = '~';
            if (rand() % 20 == 0) board[i][SCREEN_WIDTH - 2] = '*';

            if ((i + frameCount / 2) % 4 == 0) {
                board[i][SCREEN_WIDTH / 2] = '|';
                board[i][SCREEN_WIDTH / 2 - 1] = '|';
            }
        }

        // Player car
        int px = (int)player->getX();
        int py = (int)player->getY();
        if (py + 2 < SCREEN_HEIGHT) {
            board[py+0][px] = '^';
            board[py+1][px-1] = '/'; board[py+1][px] = 'M'; board[py+1][px+1] = '\\';
            board[py+2][px-1] = '|'; board[py+2][px+1] = '|';
        }

        // Enemy cars
        for (auto e : enemies) {
            int ex = (int)e->getX();
            int ey = (int)e->getY();
            if (ey >= 0 && ey + 2 < SCREEN_HEIGHT) {
                board[ey+0][ex] = 'A';
                board[ey+1][ex-1] = '['; board[ey+1][ex] = 'X'; board[ey+1][ex+1] = ']';
                board[ey+2][ex-1] = '|'; board[ey+2][ex+1] = '|';
            }
        }

        // Print board
        for (const string& line : board) cout << line << endl;
        cout << "\n SCORE: " << score << " | SPEED: " << (int)(gameSpeed * 100) << " MPH" << endl;
    }

    void run() {
        while (isRunning) {
            spawnEnemy();
            player->update(gameSpeed);

            for (int i = 0; i < enemies.size(); i++) {
                enemies[i]->update(gameSpeed);
                if (enemies[i]->isOffScreen()) {
                    delete enemies[i];
                    enemies.erase(enemies.begin() + i);
                    score++;
                    gameSpeed += 0.005;
                }
            }

            handleCollisions();
            render();
            frameCount++;
            Sleep(30);
        }
        cout << "\n\a GAME OVER! Final Score: " << score << endl;
        system("pause");
    }
};

// --- Main Menu ---
int main() {
    int choice = 0;
    while (true) {
        system("cls");
        cout << "==============================\n";
        cout << "     WELCOME TO RACER 3000    \n";
        cout << "==============================\n\n";
        cout << "Press 1 to START the game\n";
        cout << "Press 2 to EXIT\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {
            RacingEngine game;
            game.run();
            break;
        } else if (choice == 2) {
            cout << "Exiting... Bye!\n";
            break;
        } else {
            cout << "Invalid choice! Press 1 or 2.\n";
            Sleep(1000);
        }
    }
    return 0;
}
