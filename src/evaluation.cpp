#include "evaluation.h"

// ─── Piece-square tables (White's perspective, index = square, a1=0 … h8=63) ──
//
// Layout in memory: rank 1 first (index 0-7), rank 8 last (index 56-63).
// For Black pieces the square is mirrored vertically (sq ^ 56) so "advancing
// toward promotion is good" works symmetrically for both colours.

static constexpr int PAWN_PST[64] = {
//   a    b    c    d    e    f    g    h
     0,   0,   0,   0,   0,   0,   0,   0,  // rank 1  (never occupied by pawn)
     5,  10,  10, -20, -20,  10,  10,   5,  // rank 2  (starting rank — slight edge bonus)
     5,  -5, -10,   0,   0, -10,  -5,   5,  // rank 3
     0,   0,   0,  20,  20,   0,   0,   0,  // rank 4  (centre push)
     5,   5,  10,  25,  25,  10,   5,   5,  // rank 5
    10,  10,  20,  30,  30,  20,  10,  10,  // rank 6
    50,  50,  50,  50,  50,  50,  50,  50,  // rank 7  (one step from promotion)
     0,   0,   0,   0,   0,   0,   0,   0   // rank 8  (promoted — not a pawn any more)
};

static constexpr int KNIGHT_PST[64] = {
   -50, -40, -30, -30, -30, -30, -40, -50,
   -40, -20,   0,   5,   5,   0, -20, -40,
   -30,   5,  10,  15,  15,  10,   5, -30,
   -30,   0,  15,  20,  20,  15,   0, -30,
   -30,   5,  15,  20,  20,  15,   5, -30,
   -30,   0,  10,  15,  15,  10,   0, -30,
   -40, -20,   0,   0,   0,   0, -20, -40,
   -50, -40, -30, -30, -30, -30, -40, -50
};

static constexpr int BISHOP_PST[64] = {
   -20, -10, -10, -10, -10, -10, -10, -20,
   -10,   5,   0,   0,   0,   0,   5, -10,
   -10,  10,  10,  10,  10,  10,  10, -10,
   -10,   0,  10,  10,  10,  10,   0, -10,
   -10,   5,   5,  10,  10,   5,   5, -10,
   -10,   0,   5,  10,  10,   5,   0, -10,
   -10,   0,   0,   0,   0,   0,   0, -10,
   -20, -10, -10, -10, -10, -10, -10, -20
};

static constexpr int ROOK_PST[64] = {
     0,   0,   0,   5,   5,   0,   0,   0,
    -5,   0,   0,   0,   0,   0,   0,  -5,
    -5,   0,   0,   0,   0,   0,   0,  -5,
    -5,   0,   0,   0,   0,   0,   0,  -5,
    -5,   0,   0,   0,   0,   0,   0,  -5,
    -5,   0,   0,   0,   0,   0,   0,  -5,
     5,  10,  10,  10,  10,  10,  10,   5,
     0,   0,   0,   0,   0,   0,   0,   0
};

static constexpr int QUEEN_PST[64] = {
   -20, -10, -10,  -5,  -5, -10, -10, -20,
   -10,   0,   5,   0,   0,   0,   0, -10,
   -10,   5,   5,   5,   5,   5,   0, -10,
     0,   0,   5,   5,   5,   5,   0,  -5,
    -5,   0,   5,   5,   5,   5,   0,  -5,
   -10,   0,   5,   5,   5,   5,   0, -10,
   -10,   0,   0,   0,   0,   0,   0, -10,
   -20, -10, -10,  -5,  -5, -10, -10, -20
};

// King: middlegame safety — prefer castled corners, penalise centre exposure.
static constexpr int KING_PST[64] = {
    20,  30,  10,   0,   0,  10,  30,  20,  // rank 1: g1/b1 post-castle squares
    20,  20,   0,   0,   0,   0,  20,  20,
   -10, -20, -20, -20, -20, -20, -20, -10,
   -20, -30, -30, -40, -40, -30, -30, -20,
   -30, -40, -40, -50, -50, -40, -40, -30,
   -30, -40, -40, -50, -50, -40, -40, -30,
   -30, -40, -40, -50, -50, -40, -40, -30,
   -30, -40, -40, -50, -50, -40, -40, -30
};

static const int* const PST_TABLE[6] = {
    PAWN_PST, KNIGHT_PST, BISHOP_PST,
    ROOK_PST, QUEEN_PST,  KING_PST
};

// ─── pstBonus ─────────────────────────────────────────────────────────────────

int Evaluation::pstBonus(Piece p, Square sq) {
    PieceType pt = typeOf(p);
    if (pt == NO_PIECE_TYPE) return 0;
    // Mirror square vertically for Black so both sides share the same table.
    int idx = (colorOf(p) == WHITE) ? sq : (sq ^ 56);
    return PST_TABLE[pt][idx];
}

// ─── evaluate ─────────────────────────────────────────────────────────────────
// Returns material + PST score in centipawns from sideToMove's perspective.

int Evaluation::evaluate(const Board& b) {
    int score = 0;
    Color us = b.sideToMove;

    for (Square sq = 0; sq < 64; ++sq) {
        Piece p = b.pieceAt(sq);
        if (p == EMPTY) continue;

        int val = PIECE_VALUE[typeOf(p)] + pstBonus(p, sq);
        score += (colorOf(p) == us) ? val : -val;
    }

    return score;
}
