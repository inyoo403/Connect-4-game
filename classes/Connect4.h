#pragma once
#include "Game.h"
#include <cstdint>
#include <vector>
#include <stack>

class Connect4 : public Game
{
public:
    Connect4();
    ~Connect4();

    // game overrides
    void        setUpBoard() override;
    Player*     checkForWinner() override;
    bool        checkForDraw() override;
    std::string initialStateString() override;
    std::string stateString() override;
    void        setStateString(const std::string &s) override;
    bool        actionForEmptyHolder(BitHolder &holder) override;
    bool        canBitMoveFrom(Bit &bit, BitHolder &src) override;
    bool        canBitMoveFromTo(Bit &bit, BitHolder &src, BitHolder &dst) override;
    void        stopGame() override;

    // AI
    void        updateAI() override;
    bool        gameHasAI() override { return _useAI; }
    void        setUseAI(bool useAI) { _useAI = useAI; }
    Grid*       getGrid() override { return _grid; }

private:
    static const int COLS = 7;
    static const int ROWS = 6;

    // bitboard state
    uint64_t    _p1Bits;
    uint64_t    _p2Bits;
    int         _heights[COLS];

    struct Move { int col; uint64_t bit; int player; };
    std::stack<Move> _moveHistory;

    // bitboard helpers
    int         bitIndex(int col, int row) const;
    bool        isWin(uint64_t bb) const;
    bool        boardIsFull() const;
    std::vector<int> getLegalMoves() const;
    void        makeMove(int col, int playerIndex);
    void        undoMove();
    int         getLowestEmptyRow(int col) const;

    // AI
    static const int AI_DEPTH = 8;
    static const int MOVE_ORDER[COLS];
    int         minimax(int depth, int alpha, int beta, bool maximizing);
    int         evaluate() const;
    int         evaluateWindow(int countMe, int countOpp, int countEmpty) const;
    int         findBestMove();
    int         _aiIndex;

    Bit*        PieceForPlayer(int playerNumber);

    bool        _useAI;
    Grid*       _grid;
};
