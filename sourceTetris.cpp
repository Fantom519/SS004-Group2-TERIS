#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

using namespace std;

#define H 20
#define W 15

char board[H][W] = {};
int x, y, b;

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

bool canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt >= H - 1) return false;
                if (yt >= 0 && board[yt][xt] != ' ') return false;
            }
    return true;
}

void block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
                board[y + i][x + j] = blocks[b][i][j];
}

void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
                board[y + i][x + j] = ' ';
}

void initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}

void draw() {
    gotoxy(0, 0);
    for (int i = 0; i < H; i++, cout << endl)
        for (int j = 0; j < W; j++) cout << board[i][j];
}

// SV2 (Phát) sẽ viết chức năng xóa hàng đầy tại đây
void removeLine() {
    // TODO: Kiểm tra hàng đầy từ dưới lên, xóa hàng và dồn các hàng trên xuống
    
}

bool showStartMenu() {
    while (true) {
        system("cls");
        cout << "=== GAME TETRIS - NHOM F5 ===\n";
        cout << "1. Bat dau choi\n";
        cout << "2. Thoat\n";
        cout << "Chon (1-2): ";

        char c = getch();
        if (c == '1') {
            system("cls");
            return true;
        }
        if (c == '2') return false;
    }
}

int main() {
    srand((unsigned int)time(0));
    hideCursor();

    while (showStartMenu()) {
        x = 5; y = 0; b = rand() % 7;
        initBoard();

        while (1) {
            boardDelBlock();
            if (kbhit()) {
                char c = getch();
                if (c == 'a' && canMove(-1, 0)) x--;
                if (c == 'd' && canMove(1, 0)) x++;
                if (c == 'x' && canMove(0, 1)) y++;
                if (c == 'q') break;
            }

            if (canMove(0, 1)) {
                y++;
            } else {
                block2Board();
                removeLine();
                x = 5; y = 0; b = rand() % 7;
                if (!canMove(0, 0)) {
                    block2Board();
                    draw();
                    cout << "\nGAME OVER! Nhan phim bat ky de ve Menu...";
                    getch();
                    break;
                }
            }

            block2Board();
            draw();
            Sleep(400);
        }
    }

    system("cls");
    cout << "Da thoat tro choi!\n";
    return 0;
}
