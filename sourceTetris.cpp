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

    // Lấy ma trận 4x4 để vẽ khung xem trước (Next Block)
    void getPreviewMatrix(char out[4][4]) const {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) out[i][j] = shape[i][j];
    }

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
const char* getBlockColor(char cell) {
    switch (cell) {
        case 'I': return "\033[96m"; // Cyan sáng
        case 'O': return "\033[93m"; // Vàng sáng
        case 'T': return "\033[95m"; // Tím sáng
        case 'S': return "\033[92m"; // Xanh lá sáng
        case 'Z': return "\033[91m"; // Đỏ sáng
        case 'J': return "\033[94m"; // Xanh dương sáng
        case 'L': return "\033[33m"; // Cam / Vàng đậm
        default:  return "\033[0m";
    }
}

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

void draw(const Blocks* nextBlock, bool isPaused = false) {
    static bool firstDraw = true;

    if (firstDraw) {
        SetConsoleOutputCP(CP_UTF8);

        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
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
            else
                cout << getBlockColor(board[i][j]) << "██\033[0m";
        }
        cout << "\033[K\n";
    }

    cout << "\033[2;34H====================";
    cout << "\033[3;34H       TETRIS";
    cout << "\033[4;34H====================";
    cout << "\033[6;34HSCORE      : " << score << "\033[K";
    cout << "\033[7;34HHIGH SCORE : " << highScore << "\033[K";

    cout << "\033[9;34HNEXT BLOCK:";
    cout << "\033[10;34H┌────────┐";
    char preview[4][4] = {};
    if (nextBlock != nullptr) {
        nextBlock->getPreviewMatrix(preview);
    }
    for (int r = 0; r < 4; r++) {
        cout << "\033[" << (11 + r) << ";34H│";
        for (int c = 0; c < 4; c++) {
            if (preview[r][c] != ' ' && preview[r][c] != '\0') {
                cout << getBlockColor(preview[r][c]) << "██\033[0m";
            } else {
                cout << "  ";
            }
        }
        cout << "│";
    }
    cout << "\033[15;34H└────────┘";

    cout << "\033[16;34HCONTROLS";
    cout << "\033[17;34H--------------------";
    cout << "\033[18;34HLEFT/RIGHT: Move";
    cout << "\033[19;34HUP        : Rotate";
    cout << "\033[20;34HDOWN      : Move down";
    cout << "\033[21;34HSPACE     : Hard drop";
    cout << "\033[22;34HP / Q     : Pause / Quit";

    cout << "\033[24;1H\033[K";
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

void removeLine(const Blocks* nextBlock) {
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
            draw(nextBlock);
            speed = speed * 0.8;
            if (speed < 0.05) speed = 0.05;
            Sleep(200);
        }
    }

    if (linesCleared > 0) {
        calculateScore(linesCleared);
        draw(nextBlock);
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

// Xử lý màn hình Game Over & tùy chọn Chơi lại ngay (R) hoặc Về Menu (M)
bool handleGameOver() {
    saveHighScore();
    Sleep(300);
    while (kbhit()) getch();

    cout << "\033[21;1H\033[K========================================" << endl;
    cout << "\033[K               GAME OVER!               " << endl;
    cout << "\033[K  Diem cua ban: " << score << " | Ky luc: " << highScore << endl;
    cout << "\033[K  [R] Choi lai ngay  |  [M] Ve Menu     " << endl;
    cout << "\033[K========================================" << endl;

    while (true) {
        int key = getch();
        if (key == 'r' || key == 'R') {
            system("cls");
            return true;  // Chơi lại ván mới ngay lập tức
        }
        if (key == 'm' || key == 'M' || key == 27) {
            return false; // Quay về màn hình Menu chính
        }
    }
}

int main() {
    srand((unsigned int)time(0));
    hideCursor();
    highScore = loadHighScore();

    while (showStartMenu()) {
        bool playAgain = true;

        while (playAgain) {
            playAgain = false;
            score = 0;
            speed = 0.5;
            bool isPaused = false;

            initBoard();
            Blocks* currentBlock = spawnRandomBlock();
            Blocks* nextBlock = spawnRandomBlock();
            currentBlock->placeOnBoard();
            draw(nextBlock, isPaused);

            while (1) {
                if (isPaused) {
                    if (kbhit()) {
                        int c = getch();
                        if (c == 'p' || c == 'P') {
                            isPaused = false;
                            draw(nextBlock, isPaused);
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
                        draw(nextBlock, isPaused);
                        continue;
                    } else if (c == 32) {
                        // Phím Space - Hard Drop
                        int droppedRows = currentBlock->hardDrop();
                        score += droppedRows * 2;
                    } else if (c == 0 || c == 224) {
                        c = getch();
                        if (c == 75) currentBlock->moveLeft();
                        if (c == 77) currentBlock->moveRight();
                        if (c == 80) currentBlock->moveDown();
                        if (c == 72) currentBlock->rotate(); // Gọi đa hình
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
                    removeLine(nextBlock);

                    delete currentBlock;
                    currentBlock = nextBlock;
                    nextBlock = spawnRandomBlock();

                    if (!currentBlock->canMove(0, 0)) {
                        currentBlock->placeOnBoard();
                        draw(nextBlock, false);
                        playAgain = handleGameOver();
                        break;
                    }
                }

                currentBlock->placeOnBoard();
                draw(nextBlock, isPaused);
                std::this_thread::sleep_for(std::chrono::milliseconds((int)(speed * 1000)));
            }

            delete currentBlock;
            delete nextBlock;
        }
    }

    system("cls");
    cout << "Da thoat tro choi!" << endl;
    return 0;
}