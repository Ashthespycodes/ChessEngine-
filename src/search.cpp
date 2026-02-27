#include "search.h"
#include "evaluation.h"
#include "movegen.h"

// ─── negamax ──────────────────────────────────────────────────────────────────
//
// Standard negamax with alpha-beta.  The score is always from the perspective
// of the side that is currently to move (positive = good for that side).
//
// Key design for correct mate detection:
//   • Legal moves are collected FIRST at every depth, including depth == 0.
//   • If there are no legal moves: return -(MATE_SCORE - ply) for checkmate,
//     or 0 for stalemate.  This fires even at the horizon (depth == 0), so a
//     move that delivers checkmate is correctly scored as a win and not just
//     as a material imbalance.
//   • Only after confirming the position is non-terminal do we return the
//     static evaluation at depth == 0.
//
// Why collect legals at every node instead of just calling evaluate() at d==0?
//   If we returned evaluate() immediately at depth==0, a mate-in-1 move would
//   produce a position where the opponent has no legal moves and is in check —
//   but evaluate() would score it as mere material, missing the mate entirely.

int Search::negamax(Board& b, int depth, int alpha, int beta,
                    int ply, int& nodes)
{
    // ── Build the legal move list ─────────────────────────────────────────────
    // isLegal() does make → inCheck? → unmake internally, so we only call it
    // once per candidate move here and then reuse the cached legal list below.
    MoveList pseudo;
    MoveGenerator::generateAll(b, pseudo);

    MoveList legal;
    for (int i = 0; i < pseudo.size(); ++i) {
        if (b.isLegal(pseudo[i]))
            legal.push(pseudo[i]);
    }

    // ── Terminal-position detection (works at any depth, including 0) ─────────
    if (legal.size() == 0) {
        // No legal moves: checkmate or stalemate.
        // Subtract ply so the engine prefers shorter forced mates.
        return b.isInCheck(b.sideToMove)
               ? -Evaluation::MATE_SCORE + ply   // checkmate  (bad for side to move)
               :  0;                             // stalemate
    }

    // ── Horizon node: static evaluation (position is confirmed non-terminal) ──
    if (depth == 0) {
        return Evaluation::evaluate(b);
    }

    // ── Search ────────────────────────────────────────────────────────────────
    int best = -Evaluation::INF;

    for (int i = 0; i < legal.size(); ++i) {
        b.makeMove(legal[i]);
        ++nodes;

        int score = -negamax(b, depth - 1, -beta, -alpha, ply + 1, nodes);

        b.unmakeMove(legal[i]);

        if (score > best) best = score;
        if (score > alpha) {
            alpha = score;
            if (alpha >= beta) return best;   // beta cut-off
        }
    }

    return best;
}

// ─── findBestMove ─────────────────────────────────────────────────────────────
//
// Root search: like negamax but tracks which move produced the best score.

SearchResult Search::findBestMove(Board& b, int depth) {
    SearchResult result{ NULL_MOVE, -Evaluation::INF, 0 };

    // Collect legal moves at the root.
    MoveList pseudo;
    MoveGenerator::generateAll(b, pseudo);

    MoveList legal;
    for (int i = 0; i < pseudo.size(); ++i) {
        if (b.isLegal(pseudo[i]))
            legal.push(pseudo[i]);
    }

    // Already in checkmate or stalemate?
    if (legal.size() == 0) {
        result.score = b.isInCheck(b.sideToMove) ? -Evaluation::MATE_SCORE : 0;
        return result;
    }

    int alpha = -Evaluation::INF;
    int beta  =  Evaluation::INF;

    for (int i = 0; i < legal.size(); ++i) {
        b.makeMove(legal[i]);
        ++result.nodesSearched;

        int score = -negamax(b, depth - 1, -beta, -alpha, 1, result.nodesSearched);

        b.unmakeMove(legal[i]);

        if (score > result.score) {
            result.score    = score;
            result.bestMove = legal[i];
        }
        if (score > alpha) alpha = score;
    }

    return result;
}
