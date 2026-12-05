#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Board {
public:
    vector<string> grid = {
        "rnbqkbnr", "pppppppp", "........", "........",
        "........", "........", "PPPPPPPP", "RNBQKBNR"};

    char at(int r, int c) const { return grid[r][c]; }
    static bool isWhite(char p) { return isupper(p); }

    void print() const {
        cout << "\n";
        for (int r = 0; r < 8; r++) {
            cout << 8 - r << "  ";
            for (char p : grid[r]) cout << p << ' ';
            cout << "\n";
        }
        cout << "\n   a b c d e f g h\n\n";
    }

    bool pathClear(int r1, int c1, int r2, int c2) const {
        int dr = (r2 > r1) - (r2 < r1), dc = (c2 > c1) - (c2 < c1);
        for (int r = r1 + dr, c = c1 + dc; r != r2 || c != c2; r += dr, c += dc)
            if (at(r, c) != '.') return false;
        return true;
    }

    bool canMove(int r1, int c1, int r2, int c2) const {
        char p = at(r1, c1), target = at(r2, c2);
        if (p == '.' || (r1 == r2 && c1 == c2)) return false;
        if (target != '.' && isWhite(target) == isWhite(p)) return false;  // own piece

        int dr = r2 - r1, dc = c2 - c1, adr = abs(dr), adc = abs(dc);
        switch (tolower(p)) {
            case 'p': {
                int dir = isWhite(p) ? -1 : 1;
                int startRow = isWhite(p) ? 6 : 1;
                if (dc == 0 && target == '.') {
                    if (dr == dir) return true;
                    if (r1 == startRow && dr == 2 * dir && at(r1 + dir, c1) == '.') return true;
                }
                return adc == 1 && dr == dir && target != '.';  // diagonal capture
            }
            case 'n': return (adr == 2 && adc == 1) || (adr == 1 && adc == 2);
            case 'k': return adr <= 1 && adc <= 1;
            case 'r': return (dr == 0 || dc == 0) && pathClear(r1, c1, r2, c2);
            case 'b': return adr == adc && pathClear(r1, c1, r2, c2);
            case 'q': return (dr == 0 || dc == 0 || adr == adc) && pathClear(r1, c1, r2, c2);
        }
        return false;
    }

    bool inCheck(bool white) const {
        int kr = -1, kc = -1;
        for (int r = 0; r < 8; r++)
            for (int c = 0; c < 8; c++)
                if (at(r, c) == (white ? 'K' : 'k')) kr = r, kc = c;

        for (int r = 0; r < 8; r++)
            for (int c = 0; c < 8; c++)
                if (at(r, c) != '.' && isWhite(at(r, c)) != white && canMove(r, c, kr, kc))
                    return true;
        return false;
    }

    bool isLegal(int r1, int c1, int r2, int c2) {
        if (!canMove(r1, c1, r2, c2)) return false;
        bool white = isWhite(at(r1, c1));
        vector<string> saved = grid;
        makeMove(r1, c1, r2, c2);
        bool ok = !inCheck(white);
        grid = saved;
        return ok;
    }

    bool hasAnyLegalMove(bool white) {
        for (int r1 = 0; r1 < 8; r1++)
            for (int c1 = 0; c1 < 8; c1++)
                if (at(r1, c1) != '.' && isWhite(at(r1, c1)) == white)
                    for (int r2 = 0; r2 < 8; r2++)
                        for (int c2 = 0; c2 < 8; c2++)
                            if (isLegal(r1, c1, r2, c2)) return true;
        return false;
    }

    void makeMove(int r1, int c1, int r2, int c2) {
        grid[r2][c2] = grid[r1][c1];
        grid[r1][c1] = '.';
        if (grid[r2][c2] == 'P' && r2 == 0) grid[r2][c2] = 'Q';  // promote to queen
        if (grid[r2][c2] == 'p' && r2 == 7) grid[r2][c2] = 'q';
    }
};

bool parseSquare(const string& s, int& r, int& c) {
    if (s.size() != 2 || s[0] < 'a' || s[0] > 'h' || s[1] < '1' || s[1] > '8') return false;
    c = s[0] - 'a';
    r = '8' - s[1];
    return true;
}

int main() {
    Board board;
    bool whiteTurn = true;
    vector<string> history;

    while (true) {
        board.print();
        string player = whiteTurn ? "White" : "Black";

        if (!board.hasAnyLegalMove(whiteTurn)) {
            if (board.inCheck(whiteTurn))
                cout << "Checkmate! " << (whiteTurn ? "Black" : "White") << " wins.\n";
            else
                cout << "Stalemate! It's a draw.\n";
            break;
        }
        if (board.inCheck(whiteTurn)) cout << player << " is in check!\n";

        cout << player << "'s move: ";
        string from, to;
        if (!(cin >> from) || from == "quit") break;
        cin >> to;

        int r1, c1, r2, c2;
        if (!parseSquare(from, r1, c1) || !parseSquare(to, r2, c2)) {
            cout << "Type moves like: e2 e4\n";
            continue;
        }
        if (board.at(r1, c1) == '.' || Board::isWhite(board.at(r1, c1)) != whiteTurn) {
            cout << "Pick one of your own pieces.\n";
            continue;
        }
        if (!board.isLegal(r1, c1, r2, c2)) {
            cout << "That move isn't allowed.\n";
            continue;
        }

        board.makeMove(r1, c1, r2, c2);
        history.push_back(from + " " + to);
        whiteTurn = !whiteTurn;
    }

    ofstream file("moves.txt");
    for (size_t i = 0; i < history.size(); i++)
        file << i + 1 << ". " << history[i] << "\n";
    cout << "Moves saved to moves.txt\n";
    return 0;
}
