#pragma once
#include "types.h"
#include <array>

// ─── Move ─────────────────────────────────────────────────────────────────────
// Packed into 16 bits:
//   bits  [5:0]  = from square (0-63)
//   bits [11:6]  = to square   (0-63)
//   bits [15:12] = MoveFlag
struct Move {
    uint16_t data = 0;

    Move() = default;
    Move(Square from, Square to, MoveFlag flag = NORMAL)
        : data(uint16_t(from) | (uint16_t(to) << 6) | (uint16_t(flag) << 12)) {}

    Square   from()   const { return Square(data & 0x3F); }
    Square   to()     const { return Square((data >> 6) & 0x3F); }
    MoveFlag flag()   const { return MoveFlag(data >> 12); }
    bool     isNull() const { return data == 0; }

    bool operator==(const Move& o) const { return data == o.data; }
    bool operator!=(const Move& o) const { return data != o.data; }
};

constexpr Move NULL_MOVE{};

// ─── MoveList ─────────────────────────────────────────────────────────────────
// Fixed-capacity, stack-allocated list (max 256 moves per position — safe upper bound).
struct MoveList {
    std::array<Move, 256> moves;
    int count = 0;

    void push(Move m)              { moves[count++] = m; }
    Move operator[](int i)   const { return moves[i]; }
    int  size()              const { return count; }
    void clear()                   { count = 0; }

    // Range-for support
    Move* begin() { return moves.data(); }
    Move* end()   { return moves.data() + count; }
    const Move* begin() const { return moves.data(); }
    const Move* end()   const { return moves.data() + count; }
};
