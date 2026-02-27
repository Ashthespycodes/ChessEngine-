#include <iostream>
#include <string>
#include "board.h"
#include "search.h"

// ─── Helpers ──────────────────────────────────────────────────────────────────

static std::string squareName(Square sq) {
    static const char FILES[] = "abcdefgh";
    std::string s;
    s += FILES[fileOf(sq)];
    s += char('1' + rankOf(sq));
    return s;
}

static std::string moveStr(Move m) {
    if (m.isNull()) return "(none)";
    std::string s = squareName(m.from()) + squareName(m.to());
    if (m.flag() >= PROMO_N) {
        static const char PROMO[] = "nbrq";
        s += PROMO[m.flag() - PROMO_N];
    }
    return s;
}

// ─── Test cases ───────────────────────────────────────────────────────────────

struct MatePuzzle {
    const char* fen;
    const char* description;    // human-readable label
    const char* expectedMove;   // UCI string of the expected mating move
};

// All positions below have exactly one move that delivers checkmate in 1.
static const MatePuzzle PUZZLES[] = {
    {
        // White rook mates on the back rank.
        // k on a8, K on b6 covers a7/b7, Rh1 → h8#
        "k7/8/1K6/8/8/8/8/7R w - - 0 1",
        "Back-rank rook mate: Rh1-h8#",
        "h1h8"
    },
    {
        // White rook slides to the 8th rank, cutting off the king.
        // k on g8, pawns shield f7/g7/h7, Ra1 → a8#
        "6k1/5ppp/8/8/8/8/8/R5K1 w - - 0 1",
        "Back-rank rook mate: Ra1-a8#",
        "a1a8"
    },
    {
        // Fool's mate: Black queen delivers checkmate.
        // After 1.f3 e5 2.g4, Black plays Qd8-h4#
        "rnbqkbnr/pppp1ppp/8/4p3/6P1/5P2/PPPPP2P/RNBQKBNR b KQkq g3 0 2",
        "Fool's mate: Qd8-h4#",
        "d8h4"
    },
};

// ─── main ─────────────────────────────────────────────────────────────────────

int main() {
    std::cout << "=== Mate-in-1 test suite ===\n\n";

    int passed = 0, failed = 0;

    for (const auto& p : PUZZLES) {
        Board b;
        b.loadFen(p.fen);

        SearchResult r = Search::findBestMove(b, /*depth=*/1);

        bool foundMate = (r.score >= Evaluation::MATE_SCORE - 100);
        bool rightMove = (moveStr(r.bestMove) == p.expectedMove);
        bool ok        = foundMate && rightMove;

        std::cout << (ok ? "[PASS]" : "[FAIL]") << "  " << p.description << "\n"
                  << "       FEN      : " << p.fen            << "\n"
                  << "       Expected : " << p.expectedMove    << "\n"
                  << "       Got      : " << moveStr(r.bestMove)
                  << "  score=" << r.score
                  << "  nodes=" << r.nodesSearched << "\n\n";

        if (ok) ++passed; else ++failed;
    }

    std::cout << "Results: " << passed << "/" << (passed + failed)
              << " passed.\n";
    return (failed == 0) ? 0 : 1;
}
