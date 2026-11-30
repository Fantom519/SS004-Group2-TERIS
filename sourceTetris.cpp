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
            if (i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}

void draw(bool isPaused) {
    gotoxy(0, 0);
    for (int i = 0; i < H; i++, cout << endl)
        for (int j = 0; j < W; j++) cout << board[i][j];

    cout << "\n[A] Trai | [D] Phai | [X] Roi nhanh | [P] Tam dung | [Q] Thoat\n";
    if (isPaused) {
        cout << "Trang thai: DANG TAM DUNG (Nhan P de tiep tuc)...  \n";
    } else {
        cout << "Trang thai: DANG CHOI                                \n";
    }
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
        cout << "2. Huong dan dieu khien\n";
        cout << "3. Thoat\n";
        cout << "Chon (1-3): ";

        char c = getch();
        if (c == '1') {
            system("cls");
            return true;
        }
        if (c == '2') {
            system("cls");
            cout << "=== HUONG DAN DIEU KHIEN ===\n";
            cout << "- Phim A / a : Di chuyen sang trai\n";
            cout << "- Phim D / d : Di chuyen sang phai\n";
            cout << "- Phim X / x : Roi nhanh xuong\n";
            cout << "- Phim P / p : Tam dung / Tiep tuc\n";
            cout << "- Phim Q / q : Thoat ve Menu\n";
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

    while (showStartMenu()) {
        x = 5; y = 0; b = rand() % 7;
        bool isPaused = false;

        initBoard();
        block2Board();
        draw(isPaused);

        while (1) {
            char c = 0;
            if (kbhit()) {
                c = getch();
                if (c == 'p' || c == 'P') {
                    isPaused = !isPaused;
                    draw(isPaused);
                    continue;
                }
                if (c == 'q' || c == 'Q') break;
            }

            if (isPaused) {
                Sleep(100);
                continue;
            }

            boardDelBlock();
            if ((c == 'a' || c == 'A') && canMove(-1, 0)) x--;
            if ((c == 'd' || c == 'D') && canMove(1, 0)) x++;
            if ((c == 'x' || c == 'X') && canMove(0, 1)) y++;

            if (canMove(0, 1)) {
                y++;
            } else {
                block2Board();
                removeLine();
                x = 5; y = 0; b = rand() % 7;
                if (!canMove(0, 0)) {
                    block2Board();
                    draw(false);
                    cout << "\nGAME OVER! Nhan phim bat ky de ve Menu...";
                    Sleep(400);
                    while (kbhit()) getch();
                    getch();
                    break;
                }
            }

            block2Board();
            draw(isPaused);
            Sleep(400);
        }
    }

    system("cls");
    cout << "Da thoat tro choi!\n";
    return 0;
}