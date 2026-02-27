#pragma once
#include "types.h"
#include "move.h"
#include <array>
#include <vector>
#include <string>

// ─── BoardState ───────────────────────────────────────────────────────────────
// Snapshot of irreversible state, pushed before makeMove and popped in unmakeMove.
struct BoardState {
    Square  enPassantSq;
    uint8_t castlingRights;
    uint8_t halfMoveClock;
    Piece   capturedPiece;
};

// ─── Board ────────────────────────────────────────────────────────────────────
class Board {
public:
    // Mailbox: squares[sq] gives the Piece on that square (EMPTY if vacant)
    std::array<Piece, 64>  squares;

    // Fast king location access (avoids scanning the board)
    std::array<Square, 2>  kingSquare;  // [WHITE], [BLACK]

    Color   sideToMove;
    uint8_t castlingRights;  // bitmask of CastlingRight
    Square  enPassantSq;     // NO_SQ if no en passant target
    int     halfMoveClock;   // for 50-move rule
    int     fullMoveNumber;

    // History stack for unmakeMove
    std::vector<BoardState> history;

    // ── Construction ──────────────────────────────────────────────────────────
    Board();                                    // starts from initial position
    void loadFen(const std::string& fen);       // parse any FEN string
    std::string toFen() const;

    // ── Make / Unmake ─────────────────────────────────────────────────────────
    void makeMove(Move m);
    void unmakeMove(Move m);

    // ── Queries ───────────────────────────────────────────────────────────────
    bool isSquareAttacked(Square sq, Color byColor) const;
    bool isInCheck(Color c) const { return isSquareAttacked(kingSquare[c], ~c); }
    bool isLegal(Move m);   // make, check own king not in check, unmake

    Piece pieceAt(Square sq) const { return squares[sq]; }

    // ── Low-level helpers (used by movegen and makeMove) ──────────────────────
    void setPiece(Square sq, Piece p);
    void removePiece(Square sq);
    void movePieceQuiet(Square from, Square to);  // no capture check

private:
    // Updates castling rights when a piece moves from/to a corner or king square
    void updateCastlingRights(Square from, Square to);
};
