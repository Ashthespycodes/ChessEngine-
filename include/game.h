#pragma once

#include "board.h"

// ─── Game ─────────────────────────────────────────────────────────────────────
// Thin wrapper around Board that will grow to hold clocks, game result,
// player info, and move history as the engine matures.
class Game {
public:
    Game();   // starts from the standard initial position

    Board&       board()       { return b; }
    const Board& board() const { return b; }

private:
    Board b;
};
