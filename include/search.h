#pragma once
#include "board.h"
#include "move.h"
#include "evaluation.h"

// ─── SearchResult ─────────────────────────────────────────────────────────────
struct SearchResult {
    Move bestMove;       // best move found (NULL_MOVE if none)
    int  score;          // score in centipawns from sideToMove's perspective
    int  nodesSearched;  // total nodes visited (for diagnostics)
};

// ─── Search ───────────────────────────────────────────────────────────────────
class Search {
public:
    // Find the best move at the given depth.
    // depth=1 is sufficient to detect mate-in-1.
    // Returns score >= (MATE_SCORE - depth) when a forced mate is found.
    static SearchResult findBestMove(Board& b, int depth);

private:
    // Negamax with alpha-beta pruning.
    // Returns score from the perspective of the side to move at this node.
    // ply  = distance from the root (used to prefer shorter mates).
    // nodes = running counter updated in-place.
    static int negamax(Board& b, int depth, int alpha, int beta,
                       int ply, int& nodes);
};
