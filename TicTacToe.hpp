#ifndef TICTACTOE_HPP
#define TICTACTOE_HPP

#include <vector>
#include <unordered_map>
#include <cstdint>
#include <chrono>

extern const int MAX_VAL;
extern const int MIN_VAL;
extern const char EMPTY;
extern const char HUMAN;
extern const char AI;

enum TTFlag{
  EXACT,
  LOWERBOUND,
  UPPERBOUND
};

struct TTEntry{
    int value;
    int depth;
    TTFlag flag;
};

struct Move{
    int r;
    int c;
    int score;
};

class TicTacToe {
private:
    int size;
    int winCondition;

    std::vector<std::vector<char>> board;
    std::chrono::steady_clock::time_point startTime;

    int timeLimitMs = 1500;
    bool outOfTime = false;

    uint64_t currentHash;
    std::vector<std::vector<uint64_t>> zobristHuman;
    std::vector<std::vector<uint64_t>> zobristAI;
    std::unordered_map<uint64_t, TTEntry> transpositionTable;

    bool hasNeighbor(int r, int c);
    int evaluateWindow(int r, int c, int dr, int dc);
    int heuristic();
    int minimax(int depth, bool isMax, int alpha, int beta);

public:
    TicTacToe(int s, int w);
    void makeMove(int r, int c, char figure);
    void unmakeMove(int r, int c, char figure);
    void findBestMove();
    bool checkWin(char figure);
    bool isBoardFull();
    
    int getSize() const{
        return size;
    }
    char getCell(int r, int c) const{
        return board[r][c];
    }
};

#endif
