#pragma once
#include <cstdint>
#include <array>

// ─── Color ────────────────────────────────────────────────────────────────────
enum Color : uint8_t { WHITE = 0, BLACK = 1, NO_COLOR = 2 };
constexpr Color operator~(Color c) { return Color(c ^ 1); }

// ─── Piece type (without color) ───────────────────────────────────────────────
enum PieceType : uint8_t {
    PAWN = 0, KNIGHT, BISHOP, ROOK, QUEEN, KING, NO_PIECE_TYPE
};

// ─── Piece (color packed with type) ──────────────────────────────────────────
// Encoding: (PieceType << 1) | Color
// EMPTY = 12
enum Piece : uint8_t {
    W_PAWN   =  0, W_KNIGHT =  2, W_BISHOP =  4,
    W_ROOK   =  6, W_QUEEN  =  8, W_KING   = 10,
    B_PAWN   =  1, B_KNIGHT =  3, B_BISHOP =  5,
    B_ROOK   =  7, B_QUEEN  =  9, B_KING   = 11,
    EMPTY    = 12
};

constexpr Color     colorOf(Piece p)              { return Color(p & 1); }
constexpr PieceType typeOf(Piece p)               { return PieceType(p >> 1); }
constexpr Piece     makePiece(Color c, PieceType t) { return Piece((t << 1) | c); }

// ─── Square ───────────────────────────────────────────────────────────────────
// a1=0, b1=1 ... h1=7, a2=8 ... h8=63
using Square = int8_t;
constexpr Square NO_SQ = -1;

constexpr int    rankOf(Square s)               { return s >> 3; }
constexpr int    fileOf(Square s)               { return s & 7; }
constexpr Square makeSquare(int file, int rank) { return Square(rank * 8 + file); }

// ─── Castling rights (bitmask) ────────────────────────────────────────────────
enum CastlingRight : uint8_t {
    NO_CASTLING  = 0,
    W_OO  = 1,   // White kingside
    W_OOO = 2,   // White queenside
    B_OO  = 4,   // Black kingside
    B_OOO = 8,   // Black queenside
    ALL_CASTLING = 15
};

// ─── Move flags ───────────────────────────────────────────────────────────────
enum MoveFlag : uint8_t {
    NORMAL      = 0,
    DOUBLE_PUSH = 1,
    CASTLE_K    = 2,
    CASTLE_Q    = 3,
    EN_PASSANT  = 4,
    PROMO_N     = 5,
    PROMO_B     = 6,
    PROMO_R     = 7,
    PROMO_Q     = 8
};

// ─── Material values (centipawns) ─────────────────────────────────────────────
constexpr int PIECE_VALUE[7] = {
    100,    // PAWN
    320,    // KNIGHT
    330,    // BISHOP
    500,    // ROOK
    900,    // QUEEN
    20000,  // KING
    0       // NO_PIECE_TYPE
};
