#pragma once
#include "board.h"

class Evaluation {
public:
    static constexpr int MATE_SCORE = 100'000;  // centipawns — greater than any material total
    static constexpr int INF        = 200'000;  // used as ±∞ in search windows

    // Returns a score in centipawns from the perspective of board.sideToMove.
    // Positive  → good for the side to move.
    // Negative  → bad  for the side to move.
    static int evaluate(const Board& b);

private:
    // Piece-square bonus for piece p on square sq.
    static int pstBonus(Piece p, Square sq);
};
