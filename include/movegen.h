#pragma once
#include "board.h"

class MoveGenerator {
public:
    // Generate all pseudo-legal moves for the side to move.
    // Legality (king not in check) must be verified with board.isLegal().
    static int generateAll(const Board& b, MoveList& list);

    // Generate only captures (useful for quiescence search extension later).
    static int generateCaptures(const Board& b, MoveList& list);

private:
    static void genPawns  (const Board& b, MoveList& list, Color c, bool capturesOnly);
    static void genKnights(const Board& b, MoveList& list, Color c, bool capturesOnly);
    static void genBishops(const Board& b, MoveList& list, Color c, bool capturesOnly);
    static void genRooks  (const Board& b, MoveList& list, Color c, bool capturesOnly);
    static void genQueens (const Board& b, MoveList& list, Color c, bool capturesOnly);
    static void genKing   (const Board& b, MoveList& list, Color c, bool capturesOnly);
    static void genCastling(const Board& b, MoveList& list, Color c);

    // Slide along one ray direction from `from`, adding moves until blocked.
    static void genRay(const Board& b, MoveList& list,
                       Square from, int df, int dr, Color own, bool capturesOnly);
};
