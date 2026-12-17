#include <iostream>
#include <array>
#include <cstdlib>

using namespace std;

class TicTacToe {
private:
    // 儲存 9 個格子的狀態：'1'~'9' 表示尚未下棋，'X' 為 Player 1，'O' 為 Player 2
    array<char, 9> board;
    int currentPlayer; // 1 -> 'X', 2 -> 'O'

    void clearScreen() const {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    char getMark(int player) const {
        return (player == 1) ? 'X' : 'O';
    }

    bool isValidMove(int pos) const {
        if (pos < 1 || pos > 9) {
            return false;
        }
        char cell = board[pos - 1];
        return (cell != 'X' && cell != 'O');
    }

public:
    TicTacToe() {
        reset();
    }

    void reset() {
        for (int i = 0; i < 9; ++i) {
            board[i] = static_cast<char>('1' + i);
        }
        currentPlayer = 1;
    }

    void printBoard() const {
        cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";

        for (int row = 0; row < 3; ++row) {
            // 視覺分隔線與格線
            cout << "    #   #\n";
            int idx0 = row * 3;
            cout << " " << board[idx0]
                 << "  # " << board[idx0 + 1]
                 << " # " << board[idx0 + 2] << "\n";
            cout << "    #   #\n";

            if (row < 2) {
                cout << "###########\n";
            }
        }
        cout << "\n";
    }

    // 回傳 1：Player 1 (X) 獲勝；2：Player 2 (O) 獲勝；0：和局；-1：遊戲繼續
    int checkGameState() const {
        const int winLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // 橫列
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // 直行
            {0, 4, 8}, {2, 4, 6}           // 對角線
        };

        for (const auto& line : winLines) {
            char a = board[line[0]];
            char b = board[line[1]];
            char c = board[line[2]];
            if (a == b && b == c && (a == 'X' || a == 'O')) {
                return (a == 'X') ? 1 : 2;
            }
        }

        // 檢查是否還有空位
        for (char cell : board) {
            if (cell != 'X' && cell != 'O') {
                return -1;
            }
        }

        return 0; // 棋盤已滿且無人連線 -> 和局
    }

    void play() {
        int state = -1;

        while (state == -1) {
            clearScreen();
            printBoard();

            int move = 0;
            bool firstTry = true;

            while (true) {
                if (!firstTry) {
                    cout << "請重新輸入下一步\n";
                }
                firstTry = false;

                cout << "Player " << currentPlayer
                     << ", 請輸入『1~9』的數字：";

                if (!(cin >> move)) {
                    // 處理非數字輸入，避免無窮迴圈
                    cin.clear();
                    cin.ignore(10000, '\n');
                    move = -1;
                }

                if (isValidMove(move)) {
                    board[move - 1] = getMark(currentPlayer);
                    break;
                }
            }

            state = checkGameState();
            if (state == -1) {
                currentPlayer = (currentPlayer == 1) ? 2 : 1;
            }
        }

        clearScreen();
        printBoard();

        if (state == 1) {
            cout << "==>Player 1 win\n";
        } else if (state == 2) {
            cout << "==>Player 2 win\n";
        } else {
            cout << "==>Game draw\n";
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
