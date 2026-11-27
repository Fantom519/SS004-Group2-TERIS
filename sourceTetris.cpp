#include <iostream>
#include <conio.h>
#include <ctime>
#include <cstdlib>

using namespace std;

#define H 20
#define W 15
char board[H][W] = {};

int x, y;
class Blocks {
protected:
    char shape[4][4];

public:
    // Constructor khởi tạo ma trận rỗng
    Blocks() {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                shape[i][j] = ' ';
    }

    // Constructor khởi tạo hình dạng từ mẫu có sẵn
    Blocks(const char templateShape[4][4]) {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                shape[i][j] = templateShape[i][j];
    }

    virtual ~Blocks() {}

    // Hàm ảo mở sẵn để TP kế thừa và cài đặt đa hình
    virtual void rotate() {}

    // Getter truy xuất từng ô của khối
    char getCell(int r, int c) const {
        return shape[r][c];
    }
};

// Dữ liệu mẫu 7 khối cơ bản để khởi tạo đối tượng Blocks
const char SHAPES[7][4][4] = {
    {{' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}}, // I
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}}, // O
    {{' ',' ',' ',' '}, {' ','T',' ',' '}, {'T','T','T',' '}, {' ',' ',' ',' '}}, // T
    {{' ',' ',' ',' '}, {' ','S','S',' '}, {'S','S',' ',' '}, {' ',' ',' ',' '}}, // S
    {{' ',' ',' ',' '}, {'Z','Z',' ',' '}, {' ','Z','Z',' '}, {' ',' ',' ',' '}}, // Z
    {{' ',' ',' ',' '}, {'J',' ',' ',' '}, {'J','J','J',' '}, {' ',' ',' ',' '}}, // J
    {{' ',' ',' ',' '}, {' ',' ','L',' '}, {'L','L','L',' '}, {' ',' ',' ',' '}}  // L
};

Blocks* currentBlock = nullptr;

bool canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->getCell(i, j) != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt >= H - 1) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}

void block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->getCell(i, j) != ' ')
                board[y + i][x + j] = currentBlock->getCell(i, j);
}

void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->getCell(i, j) != ' ')
                board[y + i][x + j] = ' ';
}

void initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}

void draw() {
    system("cls");
    for (int i = 0; i < H; i++, cout << endl)
        for (int j = 0; j < W; j++) cout << board[i][j];
}

void removeLine() {
    int i, j;
    for (i = H - 2; i > 0; i--) {
        for (j = 0; j < W; j++)
            if (board[i][j] == ' ') break;
        if (j == W) {
            for (int ii = i; ii > 0; ii--)
                for (int jj = 0; jj < W; jj++)
                    board[ii][jj] = board[ii - 1][jj];
            i++;
            draw();
            _sleep(200);
        }
    }
}

int main() {
    srand(time(0));
    x = 5; y = 1;
    currentBlock = new Blocks(SHAPES[rand() % 7]);
    initBoard();

    while (1) {
        boardDelBlock();
        if (_kbhit()) {
            char c = _getch();
            if (c == 'a' && canMove(-1, 0)) x--;
            if (c == 'd' && canMove(1, 0)) x++;
            if (c == 'x' && canMove(0, 1)) y++;
            if (c == 'q') break;
        }
        if (canMove(0, 1)) y++;
        else {
            block2Board();
            removeLine();
            delete currentBlock;
            x = 5; y = 1;
            currentBlock = new Blocks(SHAPES[rand() % 7]);
            if (!canMove(0, 0)) break;
        }
        block2Board();
        draw();
        _sleep(500);
    }

    delete currentBlock;
    return 0;
}
