#include <iostream>
#include <fstream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>

using namespace std;

#define H 20
#define W 15

char board[H][W] = {};
int x, y, b;
char cur[4][4];        // [Phú] khối đang rơi (bản sao, để xoay không làm hỏng blocks gốc)
int score = 0;         // SV2 (Phát) cộng điểm vào biến này
int highScore = 0;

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

void initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}




void draw() {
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

    cout << "\033[21;1H";
    cout << "\033[K";

    cout << flush;
}



// SV2 (Phát) sẽ viết chức năng xóa hàng đầy tại đây
void removeLine() {
    // TODO: Kiểm tra hàng đầy từ dưới lên, xóa hàng và dồn các hàng trên xuống
}

int main() {
    srand((unsigned int)time(0));
    highScore = loadHighScore();
    initBoard();
    spawnBlock();

    while (1) {
        boardDelBlock();
        if (kbhit()) {
            int c = getch();
            if (c == 0 || c == 224) {           // phím mũi tên trả về 2 mã
                c = getch();
                if (c == 75 && canMove(-1, 0)) x--;     // trái
                if (c == 77 && canMove(1, 0)) x++;      // phải
                if (c == 80 && canMove(0, 1)) y++;      // xuống
                if (c == 72) rotateBlock();             // lên: xoay
            } else if (c == 'q') { block2Board(); break; }
        }

        if (canMove(0, 1)) {
            y++;
        } else {
            block2Board();
            removeLine();
            spawnBlock();
            if (!canMove(0, 0)) break; // Game Over
        }

        block2Board();
        draw();
        Sleep(400);
    }

    saveHighScore();
    cout << "GAME OVER! High Score: " << highScore << endl;
    cout << "Nhan phim bat ky de thoat..." << endl;
    getch();
    return 0;
}