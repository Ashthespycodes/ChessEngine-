#include "movegen.h"

// ─── Public interface ─────────────────────────────────────────────────────────

int MoveGenerator::generateAll(const Board& b, MoveList& list) {
    list.clear();
    Color c = b.sideToMove;
    genPawns  (b, list, c, false);
    genKnights(b, list, c, false);
    genBishops(b, list, c, false);
    genRooks  (b, list, c, false);
    genQueens (b, list, c, false);
    genKing   (b, list, c, false);
    genCastling(b, list, c);
    return list.count;
}

int MoveGenerator::generateCaptures(const Board& b, MoveList& list) {
    list.clear();
    Color c = b.sideToMove;
    genPawns  (b, list, c, true);
    genKnights(b, list, c, true);
    genBishops(b, list, c, true);
    genRooks  (b, list, c, true);
    genQueens (b, list, c, true);
    genKing   (b, list, c, true);
    // No castling in captures-only mode
    return list.count;
}

// ─── Ray generator (sliding pieces) ──────────────────────────────────────────

void MoveGenerator::genRay(const Board& b, MoveList& list,
                            Square from, int df, int dr,
                            Color own, bool capturesOnly) {
    int f = fileOf(from), r = rankOf(from);
    int nf = f + df, nr = r + dr;
    while (nf >= 0 && nf < 8 && nr >= 0 && nr < 8) {
        Square to = makeSquare(nf, nr);
        Piece  target = b.squares[to];
        if (target == EMPTY) {
            if (!capturesOnly) list.push(Move(from, to));
        } else {
            if (colorOf(target) != own)
                list.push(Move(from, to));  // capture
            break;  // blocked regardless
        }
        nf += df; nr += dr;
    }
}

// ─── Pawns ────────────────────────────────────────────────────────────────────

void MoveGenerator::genPawns(const Board& b, MoveList& list, Color c, bool capturesOnly) {
    Piece ownPawn   = makePiece(c, PAWN);
    int   pushDir   = (c == WHITE) ? 1 : -1;        // rank direction for push
    int   startRank = (c == WHITE) ? 1 : 6;         // rank where pawns start
    int   promoRank = (c == WHITE) ? 7 : 0;         // rank where promotion happens

    for (Square sq = 0; sq < 64; ++sq) {
        if (b.squares[sq] != ownPawn) continue;

        int f = fileOf(sq), r = rankOf(sq);

        // ── Captures (including en passant) ──────────────────────────────────
        for (int df : {-1, 1}) {
            int nf = f + df, nr = r + pushDir;
            if (nf < 0 || nf > 7 || nr < 0 || nr > 7) continue;
            Square to = makeSquare(nf, nr);

            bool isEnPassant = (to == b.enPassantSq);
            bool isCapture   = (b.squares[to] != EMPTY && colorOf(b.squares[to]) != c);

            if (isCapture || isEnPassant) {
                if (nr == promoRank) {
                    // Promotion captures
                    list.push(Move(sq, to, PROMO_Q));
                    list.push(Move(sq, to, PROMO_R));
                    list.push(Move(sq, to, PROMO_B));
                    list.push(Move(sq, to, PROMO_N));
                } else if (isEnPassant) {
                    list.push(Move(sq, to, EN_PASSANT));
                } else {
                    list.push(Move(sq, to));
                }
            }
        }

        if (capturesOnly) continue;

        // ── Single push ───────────────────────────────────────────────────────
        int nr1 = r + pushDir;
        if (nr1 < 0 || nr1 > 7) continue;
        Square pushOne = makeSquare(f, nr1);
        if (b.squares[pushOne] != EMPTY) continue;  // blocked

        if (nr1 == promoRank) {
            list.push(Move(sq, pushOne, PROMO_Q));
            list.push(Move(sq, pushOne, PROMO_R));
            list.push(Move(sq, pushOne, PROMO_B));
            list.push(Move(sq, pushOne, PROMO_N));
        } else {
            list.push(Move(sq, pushOne));
        }

        // ── Double push from starting rank ────────────────────────────────────
        if (r == startRank) {
            int nr2 = r + 2 * pushDir;
            Square pushTwo = makeSquare(f, nr2);
            if (b.squares[pushTwo] == EMPTY)
                list.push(Move(sq, pushTwo, DOUBLE_PUSH));
        }
    }
}

// ─── Knights ──────────────────────────────────────────────────────────────────

void MoveGenerator::genKnights(const Board& b, MoveList& list, Color c, bool capturesOnly) {
    Piece ownKnight = makePiece(c, KNIGHT);
    static constexpr int DF[8] = {-2,-2,-1,-1, 1, 1, 2, 2};
    static constexpr int DR[8] = {-1, 1,-2, 2,-2, 2,-1, 1};

    for (Square sq = 0; sq < 64; ++sq) {
        if (b.squares[sq] != ownKnight) continue;
        int f = fileOf(sq), r = rankOf(sq);
        for (int i = 0; i < 8; ++i) {
            int nf = f + DF[i], nr = r + DR[i];
            if (nf < 0 || nf > 7 || nr < 0 || nr > 7) continue;
            Square to = makeSquare(nf, nr);
            Piece  target = b.squares[to];
            if (target == EMPTY) {
                if (!capturesOnly) list.push(Move(sq, to));
            } else if (colorOf(target) != c) {
                list.push(Move(sq, to));  // capture
            }
        }
    }
}

// ─── Bishops ──────────────────────────────────────────────────────────────────

void MoveGenerator::genBishops(const Board& b, MoveList& list, Color c, bool capturesOnly) {
    Piece ownBishop = makePiece(c, BISHOP);
    static constexpr int DF[4] = {-1,-1, 1, 1};
    static constexpr int DR[4] = {-1, 1,-1, 1};

    for (Square sq = 0; sq < 64; ++sq) {
        if (b.squares[sq] != ownBishop) continue;
        for (int d = 0; d < 4; ++d)
            genRay(b, list, sq, DF[d], DR[d], c, capturesOnly);
    }
}

// ─── Rooks ────────────────────────────────────────────────────────────────────

void MoveGenerator::genRooks(const Board& b, MoveList& list, Color c, bool capturesOnly) {
    Piece ownRook = makePiece(c, ROOK);
    static constexpr int DF[4] = {-1, 1, 0, 0};
    static constexpr int DR[4] = { 0, 0,-1, 1};

    for (Square sq = 0; sq < 64; ++sq) {
        if (b.squares[sq] != ownRook) continue;
        for (int d = 0; d < 4; ++d)
            genRay(b, list, sq, DF[d], DR[d], c, capturesOnly);
    }
}

// ─── Queens ───────────────────────────────────────────────────────────────────

void MoveGenerator::genQueens(const Board& b, MoveList& list, Color c, bool capturesOnly) {
    Piece ownQueen = makePiece(c, QUEEN);
    static constexpr int DF[8] = {-1,-1, 1, 1,-1, 1, 0, 0};
    static constexpr int DR[8] = {-1, 1,-1, 1, 0, 0,-1, 1};

    for (Square sq = 0; sq < 64; ++sq) {
        if (b.squares[sq] != ownQueen) continue;
        for (int d = 0; d < 8; ++d)
            genRay(b, list, sq, DF[d], DR[d], c, capturesOnly);
    }
}

// ─── King ─────────────────────────────────────────────────────────────────────

void MoveGenerator::genKing(const Board& b, MoveList& list, Color c, bool capturesOnly) {
    Square sq = b.kingSquare[c];
    if (sq == NO_SQ) return;

    int f = fileOf(sq), r = rankOf(sq);
    for (int df = -1; df <= 1; ++df) {
        for (int dr = -1; dr <= 1; ++dr) {
            if (df == 0 && dr == 0) continue;
            int nf = f + df, nr = r + dr;
            if (nf < 0 || nf > 7 || nr < 0 || nr > 7) continue;
            Square to = makeSquare(nf, nr);
            Piece  target = b.squares[to];
            if (target == EMPTY) {
                if (!capturesOnly) list.push(Move(sq, to));
            } else if (colorOf(target) != c) {
                list.push(Move(sq, to));
            }
        }
    }
}

// ─── Castling ─────────────────────────────────────────────────────────────────
// Conditions checked here (pseudo-legal level):
//   1. Castling right still exists
//   2. Squares between king and rook are empty
// Legality (king not in check, not passing through check) checked in isLegal().

void MoveGenerator::genCastling(const Board& b, MoveList& list, Color c) {
    if (c == WHITE) {
        // Kingside: e1-f1-g1 must be empty; king on e1 (sq 4)
        if ((b.castlingRights & W_OO) &&
            b.squares[5] == EMPTY && b.squares[6] == EMPTY)
            list.push(Move(4, 6, CASTLE_K));

        // Queenside: d1-c1-b1 must be empty; king on e1 (sq 4)
        if ((b.castlingRights & W_OOO) &&
            b.squares[3] == EMPTY && b.squares[2] == EMPTY && b.squares[1] == EMPTY)
            list.push(Move(4, 2, CASTLE_Q));
    } else {
        // Kingside: e8-f8-g8; king on e8 (sq 60)
        if ((b.castlingRights & B_OO) &&
            b.squares[61] == EMPTY && b.squares[62] == EMPTY)
            list.push(Move(60, 62, CASTLE_K));

        // Queenside: d8-c8-b8; king on e8 (sq 60)
        if ((b.castlingRights & B_OOO) &&
            b.squares[59] == EMPTY && b.squares[58] == EMPTY && b.squares[57] == EMPTY)
            list.push(Move(60, 58, CASTLE_Q));
    }
}
