#include <iostream>
#include <fstream>
#include <conio.h>
#include <chrono>
#include <thread>
#include <ctime>
#include <cstdlib>
#include <windows.h>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};
int x, y, b;
char cur[4][4];        // [Phú] Khối đang rơi (bản sao để xoay)
int score = 0;         // [Phát] Điểm hiện tại
int highScore = 0;     // [Phú] Điểm cao nhất
double speed = 0.5;    // [Hoàng] Tốc độ rơi

// Đủ 7 khối gạch chuẩn: 0:I, 1:O, 2:T, 3:S, 4:Z, 5:J, 6:L
char blocks[7][4][4] = {
    {{' ','I',' ',' '},
     {' ','I',' ',' '},
     {' ','I',' ',' '},
     {' ','I',' ',' '}},

    {{' ',' ',' ',' '},
     {' ','O','O',' '},
     {' ','O','O',' '},
     {' ',' ',' ',' '}},

    {{' ',' ',' ',' '},
     {' ','T',' ',' '},
     {'T','T','T',' '},
     {' ',' ',' ',' '}},

    {{' ',' ',' ',' '},
     {' ','S','S',' '},
     {'S','S',' ',' '},
     {' ',' ',' ',' '}},

    {{' ',' ',' ',' '},
     {'Z','Z',' ',' '},
     {' ','Z','Z',' '},
     {' ',' ',' ',' '}},

    {{' ',' ',' ',' '},
     {'J',' ',' ',' '},
     {'J','J','J',' '},
     {' ',' ',' ',' '}},

    {{' ',' ',' ',' '},
     {' ',' ','L',' '},
     {'L','L','L',' '},
     {' ',' ',' ',' '}}
};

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

// [Phú] Sinh khối mới. y = 1 để khối I không đè lên tường trên
void spawnBlock() {
    x = 5; y = 1; b = rand() % 7;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) cur[i][j] = blocks[b][i][j];
}

bool canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur[i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}

// [Phú] Xoay 90 độ theo chiều kim đồng hồ.
// Gọi khi khối đang KHÔNG nằm trên board (sau boardDelBlock)
void rotateBlock() {
    if (b == 1) return;                 // khối O không cần xoay

    int n = (b == 0) ? 4 : 3;           // khối I xoay trong ô 4x4, còn lại 3x3
    int top = (b == 0) ? 0 : 1;

    char old[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) old[i][j] = cur[i][j];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cur[top + i][j] = old[top + n - 1 - j][i];

    // Kẹt tường/khối khác thì thử đẩy sang trái, phải (wall kick)
    int kicks[5] = {0, -1, 1, -2, 2};
    for (int k = 0; k < 5; k++)
        if (canMove(kicks[k], 0)) {
            x += kicks[k];
            return;
        }

    // Không có chỗ (kể cả chạm đáy) thì trả lại như cũ
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) cur[i][j] = old[i][j];
}

// [Phú] High Score
int loadHighScore() {
    ifstream file("highscore.txt");
    int value = 0;
    if (!(file >> value)) value = 0;    // chưa có file hoặc file lỗi
    return value;
}

void saveHighScore() {
    if (score <= highScore) return;
    highScore = score;
    ofstream file("highscore.txt");
    file << highScore;
}

void block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur[i][j] != ' ')
                board[y + i][x + j] = cur[i][j];
}

void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur[i][j] != ' ')
                board[y + i][x + j] = ' ';
}

void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}

void draw(bool isPaused = false) {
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

    // Ve ban choi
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
                cout << "██";
        }

        cout << "\033[K\n";
    }

    // Bang thong tin ben phai
    cout << "\033[2;34H";
    cout << "====================";

    cout << "\033[3;34H";
    cout << "       TETRIS";

    cout << "\033[4;34H";
    cout << "====================";

    cout << "\033[6;34H";
    cout << "SCORE: " << score;

    cout << "\033[8;34H";
    cout << "HIGH SCORE: " << highScore;

    cout << "\033[11;34H";
    cout << "CONTROLS";

    cout << "\033[12;34H";
    cout << "--------------------";

    cout << "\033[14;34H";
    cout << "LEFT  : Move";

    cout << "\033[15;34H";
    cout << "RIGHT : Move";

    cout << "\033[16;34H";
    cout << "UP    : Rotate";

    cout << "\033[17;34H";
    cout << "DOWN  : Move down";

    cout << "\033[18;34H";
    cout << "Q     : Quit";

    // Trang thai choi / tam dung cua Phong
    cout << "\033[21;1H";
    cout << "\033[K";
    if (isPaused) {
        cout << "Trang thai: DANG TAM DUNG (Nhan P de tiep tuc)...";
    } else {
        cout << "Trang thai: DANG CHOI";
    }

    cout << flush;
}

void calculateScore(int linesCleared) {
    switch (linesCleared) {
        case 1: score += 100; break; // Xóa 1 hàng (Single)
        case 2: score += 300; break; // Xóa 2 hàng (Double)
        case 3: score += 500; break; // Xóa 3 hàng (Triple)
        case 4: score += 800; break; // Xóa 4 hàng (Tetris)
        default: break;
    }
}

void removeLine() {
    int linesCleared = 0; // Đếm số hàng đầy bị xóa trong 1 lượt

    for (int i = H - 2; i > 0; i--) {
        bool isFull = true;
        for (int j = 1; j < W - 1; j++) {
            if (board[i][j] == ' ') {
                isFull = false;
                break;
            }
        }

        if (isFull) {
            linesCleared++; // Ghi nhận thêm 1 hàng được xóa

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
            speed = speed * 0.8; // Mỗi lần xóa hàng, tốc độ rơi nhanh dần
            if (speed < 0.05) speed = 0.05; // Giữ ngưỡng tối thiểu để không rơi tức thì
            Sleep(200);
        }
    }

    // Cộng điểm ngay sau khi hoàn tất việc xóa 1 - 4 hàng
    if (linesCleared > 0) {
        calculateScore(linesCleared);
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
        spawnBlock();
        block2Board();
        draw(isPaused);

        while (1) {
            if (isPaused) {
                if (kbhit()) {
                    int c = getch();
                    if (c == 'p' || c == 'P') {
                        isPaused = false;
                        draw(isPaused);
                    } else if (c == 'q' || c == 'Q') {
                        saveHighScore();
                        break;
                    }
                }
                Sleep(50);
                continue;
            }

            boardDelBlock();
            if (kbhit()) {
                int c = getch();
                if (c == 'p' || c == 'P') {
                    isPaused = true;
                    block2Board();
                    draw(isPaused);
                    continue;
                } else if (c == 0 || c == 224) {           // phím mũi tên trả về 2 mã
                    c = getch();
                    if (c == 75 && canMove(-1, 0)) x--;     // trái
                    if (c == 77 && canMove(1, 0)) x++;      // phải
                    if (c == 80 && canMove(0, 1)) y++;      // xuống
                    if (c == 72) rotateBlock();             // lên: xoay
                } else if (c == 'q' || c == 'Q') {
                    block2Board();
                    saveHighScore();
                    break;
                }
            }
            if (canMove(0,1)) y++;
            else{
                block2Board();
                removeLine();
                spawnBlock();
                if (!canMove(0, 0)) {
                    block2Board();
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
            block2Board();
            draw(isPaused);
            std::this_thread::sleep_for(std::chrono::milliseconds((int)(speed*1000)));// bien speed su dung o day
        }
    }

    system("cls");
    cout << "Da thoat tro choi!" << endl;
    return 0;
}