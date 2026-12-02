#include <iostream>
#include <fstream>
#include <conio.h>
#include <chrono>
#include <thread>
#include <ctime>
#include <cstdlib>
#include <windows.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

using namespace std;

#define H 20
#define W 15

char board[H][W] = {};
int score = 0;         // Điểm hiện tại
int highScore = 0;     // Điểm cao nhất
double speed = 0.5;    // Thời gian trễ giữa các nhịp rơi

// =========================================================================
// [Tuần 3 - OOP] LỚP CƠ SỞ TRỪU TƯỢNG BLOCKS & CÁC LỚP CON KẾ THỪA
// =========================================================================
class Blocks {
protected:
    int x, y;
    char shape[4][4];

    // Hàm hỗ trợ xoay ma trận n x n tại vị trí hàng bắt đầu top (kèm wall kick)
    void rotateMatrix(int n, int top) {
        char old[4][4];
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) old[i][j] = shape[i][j];

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                shape[top + i][j] = old[top + n - 1 - j][i];

        int kicks[5] = {0, -1, 1, -2, 2};
        for (int k = 0; k < 5; k++) {
            if (canMove(kicks[k], 0)) {
                x += kicks[k];
                return;
            }
        }

        // Không đủ chỗ xoay thì khôi phục trạng thái cũ
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) shape[i][j] = old[i][j];
    }

public:
    Blocks() : x(5), y(1) {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) shape[i][j] = ' ';
    }

    virtual ~Blocks() {}

    // Phương thức thuần ảo thể hiện tính đa hình khi xoay từng loại khối
    virtual void rotate() = 0;

    bool canMove(int dx, int dy) const {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (shape[i][j] != ' ') {
                    int xt = x + j + dx;
                    int yt = y + i + dy;
                    if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) return false;
                    if (board[yt][xt] != ' ') return false;
                }
        return true;
    }

    void moveLeft()  { if (canMove(-1, 0)) x--; }
    void moveRight() { if (canMove(1, 0))  x++; }
    void moveDown()  { if (canMove(0, 1))  y++; }
    void fallStep()  { y++; }

    // Thả rơi khối xuống thấp nhất có thể, trả về số ô đã rơi
    int hardDrop() {
        int dropped = 0;
        while (canMove(0, 1)) {
            y++;
            dropped++;
        }
        return dropped;
    }

    void placeOnBoard() const {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (shape[i][j] != ' ')
                    board[y + i][x + j] = shape[i][j];
    }

    void clearFromBoard() const {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (shape[i][j] != ' ')
                    board[y + i][x + j] = ' ';
    }

    char getCell(int i, int j) const {
        return shape[i][j];
    }
};

class BlockI : public Blocks {
public:
    BlockI() {
        shape[0][1] = 'I';
        shape[1][1] = 'I';
        shape[2][1] = 'I';
        shape[3][1] = 'I';
    }
    void rotate() override { rotateMatrix(4, 0); }
};

class BlockO : public Blocks {
public:
    BlockO() {
        shape[1][1] = 'O'; shape[1][2] = 'O';
        shape[2][1] = 'O'; shape[2][2] = 'O';
    }
    void rotate() override {}
};

class BlockT : public Blocks {
public:
    BlockT() {
        shape[1][1] = 'T';
        shape[2][0] = 'T'; shape[2][1] = 'T'; shape[2][2] = 'T';
    }
    void rotate() override { rotateMatrix(3, 1); }
};

class BlockS : public Blocks {
public:
    BlockS() {
        shape[1][1] = 'S'; shape[1][2] = 'S';
        shape[2][0] = 'S'; shape[2][1] = 'S';
    }
    void rotate() override { rotateMatrix(3, 1); }
};

class BlockZ : public Blocks {
public:
    BlockZ() {
        shape[1][0] = 'Z'; shape[1][1] = 'Z';
        shape[2][1] = 'Z'; shape[2][2] = 'Z';
    }
    void rotate() override { rotateMatrix(3, 1); }
};

class BlockJ : public Blocks {
public:
    BlockJ() {
        shape[1][0] = 'J';
        shape[2][0] = 'J'; shape[2][1] = 'J'; shape[2][2] = 'J';
    }
    void rotate() override { rotateMatrix(3, 1); }
};

class BlockL : public Blocks {
public:
    BlockL() {
        shape[1][2] = 'L';
        shape[2][0] = 'L'; shape[2][1] = 'L'; shape[2][2] = 'L';
    }
    void rotate() override { rotateMatrix(3, 1); }
};

Blocks* spawnRandomBlock() {
    switch (rand() % 7) {
        case 0: return new BlockI();
        case 1: return new BlockO();
        case 2: return new BlockT();
        case 3: return new BlockS();
        case 4: return new BlockZ();
        case 5: return new BlockJ();
        default: return new BlockL();
    }
}

// =========================================================================
// CÁC HÀM XỬ LÝ CONSOLE, ĐIỂM SỐ & LUỒNG GAME
// =========================================================================
void gotoxy(int col, int row) {
    COORD coord;
    coord.X = col;
    coord.Y = row;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

int loadHighScore() {
    ifstream file("highscore.txt");
    int value = 0;
    if (!(file >> value)) value = 0;
    return value;
}

void saveHighScore() {
    if (score <= highScore) return;
    highScore = score;
    ofstream file("highscore.txt");
    file << highScore;
}

void initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}

int getBlockColor(char type) {
    switch (type) {
        case 'I': return 11; // Xanh ngoc sang 
        case 'O': return 14; // Vang sang 
        case 'T': return 13; // Tim sang 
        case 'S': return 10; // Xanh la sang 
        case 'Z': return 12; // Do sang 
        case 'J': return 9;  // Xanh duong sang 
        case 'L': return 6;  // vang dam
        default:  return 7;  
    }
}

void draw(bool isPaused = false, const Blocks* nextBlock = nullptr) {
    static bool firstDraw = true;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    if (firstDraw) {
        SetConsoleOutputCP(CP_UTF8);

        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(
                hOut,
                mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
            );
        }

        cout << "\033[2J";
        firstDraw = false;
    }

    cout << "\033[H";

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (i == 0 && j == 0)
                cout << "┌";
            else if (i == 0 && j == W - 1)
                cout << "┐";
            else if (i == H - 1 && j == 0)
                cout << "└";
            else if (i == H - 1 && j == W - 1)
                cout << "┘";
            else if (i == 0 || i == H - 1)
                cout << "──";
            else if (j == 0 || j == W - 1)
                cout << "│";
            else if (board[i][j] == ' ' || board[i][j] == '\0')
                cout << "  ";
            else {
                cout << flush;
                SetConsoleTextAttribute(hOut, getBlockColor(board[i][j]));
                cout << "██" << flush;
                SetConsoleTextAttribute(hOut, 7);
            }
        }
        cout << "\033[K\n";
    }

    cout << "\033[2;34H====================";
    cout << "\033[3;34H       TETRIS";
    cout << "\033[4;34H====================";
    cout << "\033[6;34HSCORE: " << score;
    cout << "\033[8;34HHIGH SCORE: " << highScore;

    // Khung xem truoc khoi tiep theo (NEXT)
    cout << "\033[2;58H   NEXT";
    cout << "\033[3;58H┌────────┐";
    for (int r = 0; r < 4; r++) {
        cout << "\033[" << (4 + r) << ";58H│";
        for (int c = 0; c < 4; c++) {
            char cell = (nextBlock != nullptr) ? nextBlock->getCell(r, c) : ' ';
            if (cell != ' ' && cell != '\0') {
                cout << flush;
                SetConsoleTextAttribute(hOut, getBlockColor(cell));
                cout << "██" << flush;
                SetConsoleTextAttribute(hOut, 7);
            } else {
                cout << "  ";
            }
        }
        cout << "│";
    }
    cout << "\033[8;58H└────────┘";

    cout << "\033[11;34HCONTROLS";
    cout << "\033[12;34H--------------------";
    cout << "\033[13;34HLEFT  : Move";
    cout << "\033[14;34HRIGHT : Move";
    cout << "\033[15;34HUP    : Rotate";
    cout << "\033[16;34HDOWN  : Move down";
    cout << "\033[17;34HSPACE : Hard drop";
    cout << "\033[18;34HP     : Pause";
    cout << "\033[19;34HQ     : Quit";

    cout << "\033[21;1H\033[K";
    if (isPaused) {
        cout << "Trang thai: DANG TAM DUNG (Nhan P de tiep tuc)...";
    } else {
        cout << "Trang thai: DANG CHOI";
    }

    cout << flush;
}

void calculateScore(int linesCleared) {
    switch (linesCleared) {
        case 1: score += 100; break;
        case 2: score += 300; break;
        case 3: score += 500; break;
        case 4: score += 800; break;
        default: break;
    }
}

void removeLine() {
    int linesCleared = 0;

    for (int i = H - 2; i > 0; i--) {
        bool isFull = true;
        for (int j = 1; j < W - 1; j++) {
            if (board[i][j] == ' ') {
                isFull = false;
                break;
            }
        }

        if (isFull) {
            linesCleared++;

            for (int ii = i; ii > 1; ii--) {
                for (int jj = 1; jj < W - 1; jj++) {
                    board[ii][jj] = board[ii - 1][jj];
                }
            }
            for (int jj = 1; jj < W - 1; jj++) {
                board[1][jj] = ' ';
            }

            i++;
            draw();
            speed = speed * 0.8;
            if (speed < 0.05) speed = 0.05;
            Sleep(200);
        }
    }

    if (linesCleared > 0) {
        calculateScore(linesCleared);
        draw();
    }
}

bool showStartMenu() {
    while (true) {
        while (kbhit()) getch();
        system("cls");
        cout << "=== GAME TETRIS - NHOM F5 ===\n";
        cout << "1. Bat dau choi\n";
        cout << "2. Huong dan dieu khien\n";
        cout << "3. Thoat\n";
        cout << "Chon (1-3): ";

        char c = getch();
        if (c == '1') {
            system("cls");
            return true;
        }
        if (c == '2') {
            while (kbhit()) getch();
            system("cls");
            cout << "=== HUONG DAN DIEU KHIEN ===\n";
            cout << "- Phim Mui ten Trai  : Di chuyen sang trai\n";
            cout << "- Phim Mui ten Phai  : Di chuyen sang phai\n";
            cout << "- Phim Mui ten Len   : Xoay khoi gach\n";
            cout << "- Phim Mui ten Xuong : Roi nhanh xuong\n";
            cout << "- Phim Space         : Roi thang xuong day (Hard Drop)\n";
            cout << "- Phim P / p         : Tam dung / Tiep tuc\n";
            cout << "- Phim Q / q         : Thoat ve Menu\n";
            cout << "=============================\n";
            cout << "Nhan phim bat ky de quay lai...";
            getch();
        }
        if (c == '3') return false;
    }
}

int main() {
    srand((unsigned int)time(0));
    hideCursor();
    highScore = loadHighScore();

    while (showStartMenu()) {
        score = 0;
        speed = 0.5;
        bool isPaused = false;

        initBoard();
        Blocks* currentBlock = spawnRandomBlock();
        Blocks* nextBlock = spawnRandomBlock();
        currentBlock->placeOnBoard();
        draw(isPaused, nextBlock);

        while (1) {
            if (isPaused) {
                if (kbhit()) {
                    int c = getch();
                    if (c == 'p' || c == 'P') {
                        isPaused = false;
                        draw(isPaused, nextBlock);
                    } else if (c == 'q' || c == 'Q') {
                        saveHighScore();
                        break;
                    }
                }
                Sleep(50);
                continue;
            }

            currentBlock->clearFromBoard();
            if (kbhit()) {
                int c = getch();
                if (c == 'p' || c == 'P') {
                    isPaused = true;
                    currentBlock->placeOnBoard();
                    draw(isPaused, nextBlock);
                    continue;
                } else if (c == 32) {
                    // Hard Drop khi bấm phím Space (ASCII 32)
                    currentBlock->hardDrop();
                    currentBlock->placeOnBoard();
                    removeLine();

                    delete currentBlock;
                    currentBlock = nextBlock;
                    nextBlock = spawnRandomBlock();

                    if (!currentBlock->canMove(0, 0)) {
                        currentBlock->placeOnBoard();
                        draw(false);
                        saveHighScore();
                        cout << "\033[22;1HGAME OVER! High Score: " << highScore << endl;
                        cout << "Nhan phim bat ky de ve Menu..." << endl;
                        Sleep(400);
                        while (kbhit()) getch();
                        getch();
                        break;
                    }

                    currentBlock->placeOnBoard();
                    draw(isPaused, nextBlock);
                    std::this_thread::sleep_for(std::chrono::milliseconds((int)(speed * 1000)));
                    continue;
                } else if (c == 0 || c == 224) {
                    c = getch();
                    if (c == 75) currentBlock->moveLeft();
                    if (c == 77) currentBlock->moveRight();
                    if (c == 80) currentBlock->moveDown();
                    if (c == 72) currentBlock->rotate(); // Gọi đa hình
                } else if (c == 32) { // Phím Space - Hard Drop
                    int droppedRows = currentBlock->hardDrop();
                    score += droppedRows * 2; // Thưởng 2 điểm mỗi ô thả nhanh
                } else if (c == 'q' || c == 'Q') {
                    currentBlock->placeOnBoard();
                    saveHighScore();
                    break;
                }
            }

            if (currentBlock->canMove(0, 1)) {
                currentBlock->fallStep();
            } else {
                currentBlock->placeOnBoard();
                removeLine();

                delete currentBlock;
                currentBlock = nextBlock;
                nextBlock = spawnRandomBlock();

                if (!currentBlock->canMove(0, 0)) {
                    currentBlock->placeOnBoard();
                    draw(false);
                    saveHighScore();
                    cout << "\033[22;1HGAME OVER! High Score: " << highScore << endl;
                    cout << "Nhan phim bat ky de ve Menu..." << endl;
                    Sleep(400);
                    while (kbhit()) getch();
                    getch();
                    break;
                }
            }

            currentBlock->placeOnBoard();
            draw(isPaused, nextBlock);
            std::this_thread::sleep_for(std::chrono::milliseconds((int)(speed * 1000)));
        }

        delete currentBlock;
        delete nextBlock;
    }

    system("cls");
    cout << "Da thoat tro choi!" << endl;
    return 0;
}
