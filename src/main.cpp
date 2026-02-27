#include <iostream>
#include <string>
#include "board.h"
#include "movegen.h"

#ifdef CHESS_WITH_GUI
#include "game.h"
#include "gui.h"
#endif

// ─── Perft ────────────────────────────────────────────────────────────────────
// Counts leaf nodes at `depth`. Used to verify move generation correctness.
// Expected from start position:
//   depth 1 →       20
//   depth 2 →      400
//   depth 3 →    8,902
//   depth 4 →  197,281

uint64_t perft(Board& b, int depth) {
    if (depth == 0) return 1ULL;

    MoveList moves;
    MoveGenerator::generateAll(b, moves);

    uint64_t nodes = 0;
    for (int i = 0; i < moves.size(); ++i) {
        if (!b.isLegal(moves[i])) continue;
        b.makeMove(moves[i]);
        nodes += perft(b, depth - 1);
        b.unmakeMove(moves[i]);
    }
    return nodes;
}

// Divide: shows per-move node counts at depth 1 (useful for debugging)
void divide(Board& b, int depth) {
    MoveList moves;
    MoveGenerator::generateAll(b, moves);
    uint64_t total = 0;

    static const char FILE_CHAR[] = "abcdefgh";
    for (int i = 0; i < moves.size(); ++i) {
        Move m = moves[i];
        if (!b.isLegal(m)) continue;
        b.makeMove(m);
        uint64_t n = perft(b, depth - 1);
        b.unmakeMove(m);

        std::cout << FILE_CHAR[fileOf(m.from())] << (1 + rankOf(m.from()))
                  << FILE_CHAR[fileOf(m.to())]   << (1 + rankOf(m.to()));
        if (m.flag() >= PROMO_N) {
            static const char PROMO_CH[] = "nbrq";
            std::cout << PROMO_CH[m.flag() - PROMO_N];
        }
        std::cout << ": " << n << '\n';
        total += n;
    }
    std::cout << "\nTotal: " << total << '\n';
}

int main() {
#ifdef CHESS_WITH_GUI
    // ── GUI mode: open window and draw the board ──────────────────────────────
    Game game;
    GUI  gui(game);
    gui.run();
    return 0;
#else
    // ── Perft self-test ───────────────────────────────────────────────────────
    struct TestCase { int depth; uint64_t expected; };
    static constexpr TestCase TESTS[] = {
        {1,       20},
        {2,      400},
        {3,     8902},
        {4,   197281},
    };

    std::cout << "=== Perft self-test (start position) ===\n";
    bool allPassed = true;

    for (auto& tc : TESTS) {
        Board b;
        uint64_t result = perft(b, tc.depth);
        bool ok = (result == tc.expected);
        std::cout << "depth " << tc.depth
                  << "  result=" << result
                  << "  expected=" << tc.expected
                  << "  " << (ok ? "PASS" : "FAIL") << '\n';
        if (!ok) allPassed = false;
    }

    std::cout << "\n" << (allPassed ? "All tests PASSED." : "SOME TESTS FAILED!") << "\n\n";

    // ── Interactive divide (optional) ─────────────────────────────────────────
    std::cout << "Enter FEN (or press Enter for start position): ";
    std::string line;
    std::getline(std::cin, line);

    Board b;
    if (!line.empty()) b.loadFen(line);

    std::cout << "Enter perft depth: ";
    int depth = 1;
    std::cin >> depth;
    std::cout << "\nDivide at depth " << depth << ":\n";
    divide(b, depth);

    return allPassed ? 0 : 1;
#endif
}
