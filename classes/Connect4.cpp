#include "Connect4.h"

const int Connect4::MOVE_ORDER[7] = {3, 2, 4, 1, 5, 0, 6};

// constructor
Connect4::Connect4()
{
    _grid = new Grid(COLS, ROWS);
    _p1Bits = 0;
    _p2Bits = 0;
    _aiIndex = 1;
    _useAI = true;
    for (int i = 0; i < COLS; i++) {
        _heights[i] = i * 7;
    }
}

// destructor
Connect4::~Connect4()
{
    delete _grid;
}

// convert grid (col, row) to bitboard index
int Connect4::bitIndex(int col, int row) const
{
    return col * 7 + (5 - row);
}

// check if the given bitboard has 4 in a row
bool Connect4::isWin(uint64_t bb) const
{
    uint64_t m;
    m = bb & (bb >> 1);  if (m & (m >> 2))  return true;   // vertical
    m = bb & (bb >> 7);  if (m & (m >> 14)) return true;   // horizontal
    m = bb & (bb >> 6);  if (m & (m >> 12)) return true;   // diagonal '\'
    m = bb & (bb >> 8);  if (m & (m >> 16)) return true;   // diagonal '/'
    return false;
}

// check if all columns are full
bool Connect4::boardIsFull() const
{
    for (int i = 0; i < COLS; i++) {
        if (_heights[i] - i * 7 < ROWS) return false;
    }
    return true;
}

// get list of columns that still have space
std::vector<int> Connect4::getLegalMoves() const
{
    std::vector<int> moves;
    for (int i = 0; i < COLS; i++) {
        int col = MOVE_ORDER[i];
        if (_heights[col] - col * 7 < ROWS) {
            moves.push_back(col);
        }
    }
    return moves;
}

// drop a piece into a column and update the bitboard
void Connect4::makeMove(int col, int playerIndex)
{
    uint64_t moveBit = 1ULL << _heights[col];
    if (playerIndex == 0) {
        _p1Bits |= moveBit;
    } else {
        _p2Bits |= moveBit;
    }
    _moveHistory.push({col, moveBit, playerIndex});
    _heights[col]++;
}

// undo the last move (used by minimax)
void Connect4::undoMove()
{
    Move last = _moveHistory.top();
    _moveHistory.pop();
    _heights[last.col]--;
    if (last.player == 0) {
        _p1Bits ^= last.bit;
    } else {
        _p2Bits ^= last.bit;
    }
}

// get the lowest empty row in a column, or -1 if full
int Connect4::getLowestEmptyRow(int col) const
{
    int pieces = _heights[col] - col * 7;
    if (pieces >= ROWS) return -1;
    return ROWS - 1 - pieces;
}

// create a red or yellow piece for the given player
Bit* Connect4::PieceForPlayer(int playerNumber)
{
    Bit *bit = new Bit();
    bit->LoadTextureFromFile(playerNumber == 0 ? "red.png" : "yellow.png");
    bit->setOwner(getPlayerAt(playerNumber));
    bit->setGameTag(playerNumber + 1);
    return bit;
}

// set up the board and reset everything
void Connect4::setUpBoard()
{
    setNumberOfPlayers(2);
    _gameOptions.rowX = COLS;
    _gameOptions.rowY = ROWS;
    _grid->initializeSquares(80, "square.png");

    _p1Bits = 0;
    _p2Bits = 0;
    for (int i = 0; i < COLS; i++) {
        _heights[i] = i * 7;
    }
    while (!_moveHistory.empty()) _moveHistory.pop();

    if (gameHasAI()) {
        setAIPlayer(1);
        _aiIndex = 1;
    }

    startGame();
}

// handle clicking on an empty square to drop a piece
bool Connect4::actionForEmptyHolder(BitHolder &holder)
{
    if (isWin(_p1Bits) || isWin(_p2Bits) || boardIsFull()) return false;

    ChessSquare* clickedSquare = dynamic_cast<ChessSquare*>(&holder);
    if (!clickedSquare) return false;

    int col = clickedSquare->getColumn();
    int targetRow = getLowestEmptyRow(col);
    if (targetRow < 0) return false;

    ChessSquare* targetSquare = _grid->getSquare(col, targetRow);
    if (!targetSquare) return false;

    int playerIdx = getCurrentPlayer()->playerNumber();
    Bit* bit = PieceForPlayer(playerIdx);

    // falling animation from top
    ChessSquare* topSquare = _grid->getSquare(col, 0);
    if (topSquare) {
        bit->setPosition(topSquare->getPosition());
    }

    targetSquare->setBit(bit);
    bit->moveTo(targetSquare->getPosition());

    makeMove(col, playerIdx);

    endTurn();
    return true;
}

// no dragging allowed in connect-4
bool Connect4::canBitMoveFrom(Bit &bit, BitHolder &src)
{
    return false;
}

// no dragging allowed in connect-4
bool Connect4::canBitMoveFromTo(Bit &bit, BitHolder &src, BitHolder &dst)
{
    return false;
}

// clean up the board and reset state
void Connect4::stopGame()
{
    _grid->forEachSquare([](ChessSquare* square, int x, int y) {
        square->destroyBit();
    });
    _p1Bits = 0;
    _p2Bits = 0;
    for (int i = 0; i < COLS; i++) {
        _heights[i] = i * 7;
    }
    while (!_moveHistory.empty()) _moveHistory.pop();
}

// return the winner, or nullptr if no winner yet
Player* Connect4::checkForWinner()
{
    if (isWin(_p1Bits)) return getPlayerAt(0);
    if (isWin(_p2Bits)) return getPlayerAt(1);
    return nullptr;
}

// return true if the board is full with no winner
bool Connect4::checkForDraw()
{
    if (isWin(_p1Bits) || isWin(_p2Bits)) return false;
    return boardIsFull();
}

// return empty board state string
std::string Connect4::initialStateString()
{
    return std::string(COLS * ROWS, '0');
}

// convert current board to a string
std::string Connect4::stateString()
{
    std::string s(COLS * ROWS, '0');
    _grid->forEachSquare([&](ChessSquare* square, int x, int y) {
        Bit *bit = square->bit();
        if (bit) {
            s[y * COLS + x] = std::to_string(bit->getOwner()->playerNumber() + 1)[0];
        }
    });
    return s;
}

// restore board from a state string
void Connect4::setStateString(const std::string &s)
{
    _grid->forEachSquare([](ChessSquare* square, int x, int y) {
        square->destroyBit();
    });
    _p1Bits = 0;
    _p2Bits = 0;
    for (int i = 0; i < COLS; i++) {
        _heights[i] = i * 7;
    }
    while (!_moveHistory.empty()) _moveHistory.pop();

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            int index = y * COLS + x;
            if (index >= (int)s.length()) break;
            int playerNumber = s[index] - '0';
            if (playerNumber > 0) {
                ChessSquare* square = _grid->getSquare(x, y);
                if (square) {
                    Bit* bit = PieceForPlayer(playerNumber - 1);
                    bit->setPosition(square->getPosition());
                    square->setBit(bit);
                    int bi = bitIndex(x, y);
                    if (playerNumber == 1) {
                        _p1Bits |= (1ULL << bi);
                    } else {
                        _p2Bits |= (1ULL << bi);
                    }
                }
            }
        }
    }

    // rebuild column heights from bitboard
    uint64_t allBits = _p1Bits | _p2Bits;
    for (int col = 0; col < COLS; col++) {
        _heights[col] = col * 7;
        for (int p = 0; p < ROWS; p++) {
            int bi = col * 7 + p;
            if (allBits & (1ULL << bi)) {
                _heights[col] = bi + 1;
            } else {
                break;
            }
        }
    }
}

// score a window of 4 cells for AI evaluation
int Connect4::evaluateWindow(int countMe, int countOpp, int countEmpty) const
{
    (void)countEmpty;
    if (countMe == 4) return 100000;
    if (countMe == 3 && countOpp == 0) return 50;
    if (countMe == 2 && countOpp == 0) return 10;
    if (countOpp == 3 && countMe == 0) return -80;
    if (countOpp == 2 && countMe == 0) return -8;
    return 0;
}

// evaluate the entire board and return a score for the AI
int Connect4::evaluate() const
{
    uint64_t myBits  = (_aiIndex == 0) ? _p1Bits : _p2Bits;
    uint64_t oppBits = (_aiIndex == 0) ? _p2Bits : _p1Bits;
    int score = 0;

    // center column bonus
    for (int row = 0; row < ROWS; row++) {
        int idx = bitIndex(3, row);
        if ((myBits >> idx) & 1) score += 3;
    }

    auto scoreWindow = [&](int c0, int r0, int dc, int dr) -> int {
        int countMe = 0, countOpp = 0, countEmpty = 0;
        for (int i = 0; i < 4; i++) {
            int idx = bitIndex(c0 + i * dc, r0 + i * dr);
            if      ((myBits  >> idx) & 1) countMe++;
            else if ((oppBits >> idx) & 1) countOpp++;
            else                           countEmpty++;
        }
        return evaluateWindow(countMe, countOpp, countEmpty);
    };

    // horizontal
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col <= COLS - 4; col++)
            score += scoreWindow(col, row, 1, 0);

    // vertical
    for (int col = 0; col < COLS; col++)
        for (int row = 0; row <= ROWS - 4; row++)
            score += scoreWindow(col, row, 0, 1);

    // diagonal '\'
    for (int row = 0; row <= ROWS - 4; row++)
        for (int col = 0; col <= COLS - 4; col++)
            score += scoreWindow(col, row, 1, 1);

    // diagonal '/'
    for (int row = 3; row < ROWS; row++)
        for (int col = 0; col <= COLS - 4; col++)
            score += scoreWindow(col, row, 1, -1);

    return score;
}

// minimax with alpha-beta pruning
int Connect4::minimax(int depth, int alpha, int beta, bool maximizing)
{
    if (isWin(_p1Bits))
        return (_aiIndex == 0) ? (100000 + depth) : -(100000 + depth);
    if (isWin(_p2Bits))
        return (_aiIndex == 1) ? (100000 + depth) : -(100000 + depth);
    if (boardIsFull()) return 0;
    if (depth == 0) return evaluate();

    std::vector<int> moves = getLegalMoves();

    if (maximizing) {
        int maxEval = -10000000;
        for (int col : moves) {
            makeMove(col, _aiIndex);
            int eval = minimax(depth - 1, alpha, beta, false);
            undoMove();
            if (eval > maxEval) maxEval = eval;
            if (maxEval > alpha) alpha = maxEval;
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int humanIdx = (_aiIndex == 0) ? 1 : 0;
        int minEval = 10000000;
        for (int col : moves) {
            makeMove(col, humanIdx);
            int eval = minimax(depth - 1, alpha, beta, true);
            undoMove();
            if (eval < minEval) minEval = eval;
            if (minEval < beta) beta = minEval;
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

// find the best column for the AI to play
int Connect4::findBestMove()
{
    std::vector<int> moves = getLegalMoves();
    if (moves.empty()) return -1;

    int humanIdx = (_aiIndex == 0) ? 1 : 0;

    // check for immediate win
    for (int col : moves) {
        makeMove(col, _aiIndex);
        bool wins = isWin((_aiIndex == 0) ? _p1Bits : _p2Bits);
        undoMove();
        if (wins) return col;
    }

    // block opponent's immediate win
    for (int col : moves) {
        makeMove(col, humanIdx);
        bool wins = isWin((humanIdx == 0) ? _p1Bits : _p2Bits);
        undoMove();
        if (wins) return col;
    }

    // run full minimax search
    int bestCol = moves[0];
    int bestScore = -10000000;

    for (int col : moves) {
        makeMove(col, _aiIndex);
        int score = minimax(AI_DEPTH - 1, -10000000, 10000000, false);
        undoMove();
        if (score > bestScore) {
            bestScore = score;
            bestCol = col;
        }
    }

    return bestCol;
}

// called each frame when it's the AI's turn
void Connect4::updateAI()
{
    if (isWin(_p1Bits) || isWin(_p2Bits) || boardIsFull()) return;

    // wait for animations to finish
    bool animating = false;
    _grid->forEachSquare([&animating](ChessSquare* square, int x, int y) {
        if (square->bit() && square->bit()->getMoving()) {
            animating = true;
        }
    });
    if (animating) return;

    int bestCol = findBestMove();
    if (bestCol >= 0) {
        int targetRow = getLowestEmptyRow(bestCol);
        if (targetRow >= 0) {
            ChessSquare* targetSquare = _grid->getSquare(bestCol, targetRow);
            if (targetSquare) {
                actionForEmptyHolder(*targetSquare);
            }
        }
    }
}
