/*
 * ================================================================
 *   Mini Game Project - C++
 *   Game 1 : Tic Tac Toe  (2 Players / vs Computer)
 *   Game 2 : Snake Game   (Console-based)
 *
 *   Demonstrates:
 *     • Arrays & 2D arrays
 *     • Loops (for, while, do-while)
 *     • Conditional logic (if/else, switch)
 *     • Functions
 *     • Win/Loss/Draw detection
 *     • Replay option
 *     • Dynamic board display
 * ================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <limits>
#include <algorithm>

#ifdef _WIN32
  #include <conio.h>
  #include <windows.h>
  #define CLEAR "cls"
  #define SLEEP(ms) Sleep(ms)
  char getKey() { return _getch(); }
#else
  #include <termios.h>
  #include <unistd.h>
  #define CLEAR "clear"
  #define SLEEP(ms) usleep((ms)*1000)
  char getKey() {
      struct termios oldt, newt;
      tcgetattr(STDIN_FILENO, &oldt);
      newt = oldt;
      newt.c_lflag &= ~(ICANON | ECHO);
      tcsetattr(STDIN_FILENO, TCSANOW, &newt);
      char ch = getchar();
      tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
      return ch;
  }
#endif

using namespace std;

// ────────────────────────────────────────────
//  Shared Utilities
// ────────────────────────────────────────────
void cls()  { system(CLEAR); }

void printLine(char ch = '=', int w = 50) {
    cout << string(w, ch) << "\n";
}

void clearIn() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pressEnter() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ════════════════════════════════════════════
//
//   GAME 1 : TIC TAC TOE
//
// ════════════════════════════════════════════

namespace TicTacToe {

// ── Board ────────────────────────────────────
char board[3][3];
int  winsX = 0, winsO = 0, draws = 0;

void resetBoard() {
    int n = 1;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = '0' + n++;
}

void drawBoard() {
    cls();
    printLine('=', 36);
    cout << "      T I C - T A C - T O E\n";
    printLine('=', 36);
    cout << "\n";
    cout << "   Score  X:" << winsX
         << "  O:" << winsO
         << "  Draws:" << draws << "\n\n";

    for (int r = 0; r < 3; r++) {
        cout << "     ";
        for (int c = 0; c < 3; c++) {
            char ch = board[r][c];
            if (ch == 'X')       cout << " \033[31mX\033[0m ";
            else if (ch == 'O')  cout << " \033[34mO\033[0m ";
            else                 cout << " " << ch << " ";
            if (c < 2) cout << "|";
        }
        cout << "\n";
        if (r < 2) cout << "     ---+---+---\n";
    }
    cout << "\n";
}

bool checkWin(char p) {
    // rows & cols
    for (int i = 0; i < 3; i++) {
        if (board[i][0]==p && board[i][1]==p && board[i][2]==p) return true;
        if (board[0][i]==p && board[1][i]==p && board[2][i]==p) return true;
    }
    // diagonals
    if (board[0][0]==p && board[1][1]==p && board[2][2]==p) return true;
    if (board[0][2]==p && board[1][1]==p && board[2][0]==p) return true;
    return false;
}

bool isBoardFull() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] != 'X' && board[r][c] != 'O') return false;
    return true;
}

bool makeMove(char player, int pos) {
    int r = (pos - 1) / 3;
    int c = (pos - 1) % 3;
    if (board[r][c] == 'X' || board[r][c] == 'O') return false;
    board[r][c] = player;
    return true;
}

// Computer AI – tries to win, blocks, else random
int computerMove() {
    // Try to win
    for (int i = 1; i <= 9; i++) {
        int r=(i-1)/3, c=(i-1)%3;
        if (board[r][c]!='X' && board[r][c]!='O') {
            board[r][c]='O';
            if (checkWin('O')) { board[r][c]='O'; return i; }
            board[r][c]='0'+i;
        }
    }
    // Block player
    for (int i = 1; i <= 9; i++) {
        int r=(i-1)/3, c=(i-1)%3;
        if (board[r][c]!='X' && board[r][c]!='O') {
            board[r][c]='X';
            if (checkWin('X')) { board[r][c]='O'; return i; }
            board[r][c]='0'+i;
        }
    }
    // Take center
    if (board[1][1]!='X' && board[1][1]!='O') { board[1][1]='O'; return 5; }
    // Random
    vector<int> avail;
    for (int i=1;i<=9;i++) {
        int r=(i-1)/3,c=(i-1)%3;
        if (board[r][c]!='X'&&board[r][c]!='O') avail.push_back(i);
    }
    if (!avail.empty()) {
        int pos = avail[rand()%avail.size()];
        int r=(pos-1)/3,c=(pos-1)%3;
        board[r][c]='O';
        return pos;
    }
    return -1;
}

void playTwoPlayer() {
    string p1, p2;
    cout << "  Player 1 Name (X): "; clearIn(); getline(cin, p1);
    cout << "  Player 2 Name (O): "; getline(cin, p2);

    char replay;
    do {
        resetBoard();
        char current = 'X';
        bool gameOver = false;

        while (!gameOver) {
            drawBoard();
            string& name = (current=='X') ? p1 : p2;
            cout << "  " << name << " (" << current << ") — Enter position (1-9): ";
            int pos; cin >> pos; clearIn();
            if (pos < 1 || pos > 9 || !makeMove(current, pos)) {
                cout << "  Invalid move! Try again.\n";
                SLEEP(800); continue;
            }
            if (checkWin(current)) {
                drawBoard();
                cout << "  🎉  " << name << " WINS!\n";
                (current=='X') ? winsX++ : winsO++;
                gameOver = true;
            } else if (isBoardFull()) {
                drawBoard();
                cout << "  🤝  It's a DRAW!\n";
                draws++; gameOver = true;
            }
            current = (current=='X') ? 'O' : 'X';
        }
        cout << "\n  Play again? (y/n): "; cin >> replay; clearIn();
    } while (replay=='y'||replay=='Y');
}

void playVsComputer() {
    string p1;
    cout << "  Your Name (X): "; clearIn(); getline(cin, p1);
    cout << "  Difficulty [1] Easy  [2] Hard: ";
    int diff; cin >> diff; clearIn();

    char replay;
    do {
        resetBoard();
        bool gameOver = false;
        char current = 'X';

        while (!gameOver) {
            drawBoard();
            if (current == 'X') {
                cout << "  " << p1 << " (X) — Enter position (1-9): ";
                int pos; cin >> pos; clearIn();
                if (pos<1||pos>9||!makeMove('X',pos)) {
                    cout << "  Invalid! Try again.\n"; SLEEP(700); continue;
                }
            } else {
                cout << "  Computer thinking...\n"; SLEEP(600);
                if (diff == 1) {
                    // Easy: random
                    vector<int> avail;
                    for (int i=1;i<=9;i++) { int r=(i-1)/3,c=(i-1)%3; if(board[r][c]!='X'&&board[r][c]!='O') avail.push_back(i); }
                    if (!avail.empty()) { int pos=avail[rand()%avail.size()]; int r=(pos-1)/3,c=(pos-1)%3; board[r][c]='O'; }
                } else {
                    computerMove();
                }
            }
            if (checkWin(current)) {
                drawBoard();
                if (current=='X') { cout << "  🎉  " << p1 << " WINS!\n"; winsX++; }
                else               { cout << "  🤖  Computer WINS!\n"; winsO++; }
                gameOver = true;
            } else if (isBoardFull()) {
                drawBoard(); cout << "  🤝  DRAW!\n"; draws++; gameOver = true;
            }
            current = (current=='X') ? 'O' : 'X';
        }
        cout << "\n  Play again? (y/n): "; cin >> replay; clearIn();
    } while (replay=='y'||replay=='Y');
}

void run() {
    cls();
    printLine('=', 36);
    cout << "      T I C - T A C - T O E\n";
    printLine('=', 36);
    cout << "\n  [1] Two Players\n  [2] vs Computer\n  [0] Back\n  Choice: ";
    int ch; cin >> ch; clearIn();
    if      (ch==1) playTwoPlayer();
    else if (ch==2) playVsComputer();
}

} // namespace TicTacToe

// ════════════════════════════════════════════
//
//   GAME 2 : SNAKE GAME
//
// ════════════════════════════════════════════

namespace SnakeGame {

const int W = 20;
const int H = 16;

enum Dir { UP, DOWN, LEFT, RIGHT };

struct Point { int x, y; };

int   score, highScore = 0, level;
bool  gameOver;
Dir   dir;
Point food;
vector<Point> snake;

void placeFood() {
    bool ok;
    do {
        ok = true;
        food = { rand() % (W-2) + 1, rand() % (H-2) + 1 };
        for (auto& p : snake)
            if (p.x==food.x && p.y==food.y) { ok=false; break; }
    } while (!ok);
}

void init() {
    snake.clear();
    snake.push_back({W/2,   H/2});
    snake.push_back({W/2-1, H/2});
    snake.push_back({W/2-2, H/2});
    dir      = RIGHT;
    score    = 0;
    level    = 1;
    gameOver = false;
    placeFood();
}

void draw() {
    cls();
    printLine('-', W+2);
    cout << " SNAKE  Score:" << setw(4) << score
         << "  High:" << setw(4) << highScore
         << "  Level:" << level << "\n";
    printLine('-', W+2);

    for (int y = 0; y < H; y++) {
        cout << "|";
        for (int x = 0; x < W; x++) {
            if (x==0||x==W-1||y==0||y==H-1) { cout << "#"; continue; }
            bool drawn = false;
            if (snake[0].x==x && snake[0].y==y) { cout << "O"; drawn=true; }
            else {
                for (int i=1;i<(int)snake.size();i++)
                    if (snake[i].x==x && snake[i].y==y) { cout << "o"; drawn=true; break; }
            }
            if (!drawn) {
                if (food.x==x && food.y==y) cout << "*";
                else cout << " ";
            }
        }
        cout << "|\n";
    }
    printLine('-', W+2);
    cout << " WASD / Arrow Keys to move  |  Q to quit\n";
}

void update() {
    Point head = snake[0];
    switch(dir) {
        case UP:    head.y--; break;
        case DOWN:  head.y++; break;
        case LEFT:  head.x--; break;
        case RIGHT: head.x++; break;
    }
    // Wall collision
    if (head.x<=0||head.x>=W-1||head.y<=0||head.y>=H-1) { gameOver=true; return; }
    // Self collision
    for (auto& p : snake)
        if (p.x==head.x && p.y==head.y) { gameOver=true; return; }

    snake.insert(snake.begin(), head);

    if (head.x==food.x && head.y==food.y) {
        score += 10 * level;
        if (score > highScore) highScore = score;
        level = score/50 + 1;
        placeFood();
    } else {
        snake.pop_back();
    }
}

void run() {
    cls();
    printLine('=', 40);
    cout << "          S N A K E  G A M E\n";
    printLine('=', 40);
    cout << "\n  Controls:\n";
    cout << "    W / ↑  = Up\n";
    cout << "    S / ↓  = Down\n";
    cout << "    A / ←  = Left\n";
    cout << "    D / →  = Right\n";
    cout << "    Q      = Quit\n\n";
    cout << "  Press Enter to start...";
    cin.ignore(); cin.get();

    char replay;
    do {
        init();
        while (!gameOver) {
            draw();
            // Non-blocking input check
#ifdef _WIN32
            if (_kbhit()) {
                char k = _getch();
                if (k == 'w' || k == 'W' || k == 72) { if(dir!=DOWN)  dir=UP;    }
                if (k == 's' || k == 'S' || k == 80) { if(dir!=UP)    dir=DOWN;  }
                if (k == 'a' || k == 'A' || k == 75) { if(dir!=RIGHT) dir=LEFT;  }
                if (k == 'd' || k == 'D' || k == 77) { if(dir!=LEFT)  dir=RIGHT; }
                if (k == 'q' || k == 'Q') { gameOver=true; }
            }
#else
            // On Linux/macOS use timed input
            struct timeval tv = {0, 100000};
            fd_set fds; FD_ZERO(&fds); FD_SET(STDIN_FILENO, &fds);
            struct termios oldt, newt;
            tcgetattr(STDIN_FILENO, &oldt);
            newt = oldt; newt.c_lflag &= ~(ICANON|ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);
            if (select(1, &fds, NULL, NULL, &tv) > 0) {
                char k = getchar();
                if (k=='w'||k=='W') { if(dir!=DOWN)  dir=UP;    }
                if (k=='s'||k=='S') { if(dir!=UP)    dir=DOWN;  }
                if (k=='a'||k=='A') { if(dir!=RIGHT) dir=LEFT;  }
                if (k=='d'||k=='D') { if(dir!=LEFT)  dir=RIGHT; }
                if (k=='q'||k=='Q') gameOver=true;
            }
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif
            update();
            SLEEP(200 - min(level*15, 150));
        }

        draw();
        cout << "\n  ☠  GAME OVER!\n";
        cout << "  Final Score : " << score     << "\n";
        cout << "  High Score  : " << highScore << "\n";
        cout << "  Level       : " << level     << "\n";
        cout << "\n  Play again? (y/n): ";
        cin >> replay; clearIn();
    } while (replay=='y'||replay=='Y');
}

} // namespace SnakeGame

// ════════════════════════════════════════════
//  SCOREBOARD (simple session-based)
// ════════════════════════════════════════════
void showScoreboard() {
    cls();
    printLine('=', 40);
    cout << "         S C O R E B O A R D\n";
    printLine('=', 40);
    cout << "\n  Tic Tac Toe\n";
    cout << "    X Wins  : " << TicTacToe::winsX << "\n";
    cout << "    O Wins  : " << TicTacToe::winsO << "\n";
    cout << "    Draws   : " << TicTacToe::draws << "\n";
    cout << "\n  Snake Game\n";
    cout << "    High Score : " << SnakeGame::highScore << "\n";
    printLine('=', 40);
    pressEnter();
}

// ════════════════════════════════════════════
//  MAIN MENU
// ════════════════════════════════════════════
int main() {
    srand((unsigned)time(nullptr));
    int choice;
    do {
        cls();
        printLine('=', 40);
        cout << "      M I N I  G A M E  P R O J E C T\n";
        printLine('=', 40);
        cout << "\n";
        cout << "  [1]  Tic Tac Toe\n";
        cout << "  [2]  Snake Game\n";
        cout << "  [3]  Scoreboard\n";
        cout << "  [0]  Exit\n";
        printLine('-', 40);
        cout << "  Choice: ";
        if (!(cin >> choice)) { clearIn(); choice = -1; }

        switch (choice) {
            case 1: TicTacToe::run(); break;
            case 2: SnakeGame::run(); break;
            case 3: showScoreboard(); break;
            case 0: break;
            default:
                cout << "\n  Invalid option.\n"; SLEEP(700);
        }
    } while (choice != 0);

    cls();
    cout << "\n  Thanks for playing! Goodbye 🎮\n\n";
    return 0;
}
