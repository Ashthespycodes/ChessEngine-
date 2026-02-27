#include "board.h"
#include <sstream>
#include <stdexcept>
#include <cctype>

// ─── Starting position FEN ────────────────────────────────────────────────────
static constexpr const char* START_FEN =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

// ─── Construction ─────────────────────────────────────────────────────────────

Board::Board() {
    loadFen(START_FEN);
}

// ─── Low-level piece helpers ──────────────────────────────────────────────────

void Board::setPiece(Square sq, Piece p) {
    squares[sq] = p;
    if (typeOf(p) == KING)
        kingSquare[colorOf(p)] = sq;
}

void Board::removePiece(Square sq) {
    squares[sq] = EMPTY;
}

void Board::movePieceQuiet(Square from, Square to) {
    Piece p = squares[from];
    squares[to]   = p;
    squares[from] = EMPTY;
    if (typeOf(p) == KING)
        kingSquare[colorOf(p)] = to;
}

// ─── FEN parser ───────────────────────────────────────────────────────────────

void Board::loadFen(const std::string& fen) {
    squares.fill(EMPTY);
    kingSquare = { NO_SQ, NO_SQ };
    history.clear();

    std::istringstream ss(fen);
    std::string piecePart, sidePart, castlePart, epPart;
    int halfMove = 0, fullMove = 1;
    ss >> piecePart >> sidePart >> castlePart >> epPart >> halfMove >> fullMove;

    // Piece placement (rank 8 down to rank 1)
    int rank = 7, file = 0;
    for (char c : piecePart) {
        if (c == '/') { --rank; file = 0; }
        else if (std::isdigit(c)) { file += (c - '0'); }
        else {
            Color     col = std::isupper(c) ? WHITE : BLACK;
            PieceType pt;
            switch (std::tolower(c)) {
                case 'p': pt = PAWN;   break;
                case 'n': pt = KNIGHT; break;
                case 'b': pt = BISHOP; break;
                case 'r': pt = ROOK;   break;
                case 'q': pt = QUEEN;  break;
                case 'k': pt = KING;   break;
                default:  pt = NO_PIECE_TYPE; break;
            }
            if (pt != NO_PIECE_TYPE)
                setPiece(makeSquare(file, rank), makePiece(col, pt));
            ++file;
        }
    }

    sideToMove = (sidePart == "w") ? WHITE : BLACK;

    castlingRights = NO_CASTLING;
    for (char c : castlePart) {
        switch (c) {
            case 'K': castlingRights |= W_OO;  break;
            case 'Q': castlingRights |= W_OOO; break;
            case 'k': castlingRights |= B_OO;  break;
            case 'q': castlingRights |= B_OOO; break;
        }
    }

    enPassantSq = NO_SQ;
    if (epPart != "-" && epPart.size() >= 2) {
        int epFile = epPart[0] - 'a';
        int epRank = epPart[1] - '1';
        enPassantSq = makeSquare(epFile, epRank);
    }

    halfMoveClock  = halfMove;
    fullMoveNumber = fullMove;
}

// ─── FEN serialiser ───────────────────────────────────────────────────────────

std::string Board::toFen() const {
    static const char PIECE_CHAR[13] = {
        'P','p','N','n','B','b','R','r','Q','q','K','k','.'
    };
    std::string fen;

    for (int r = 7; r >= 0; --r) {
        int empty = 0;
        for (int f = 0; f < 8; ++f) {
            Piece p = squares[makeSquare(f, r)];
            if (p == EMPTY) { ++empty; }
            else {
                if (empty) { fen += char('0' + empty); empty = 0; }
                fen += PIECE_CHAR[p];
            }
        }
        if (empty) fen += char('0' + empty);
        if (r > 0) fen += '/';
    }

    fen += (sideToMove == WHITE) ? " w " : " b ";

    std::string castle;
    if (castlingRights & W_OO)  castle += 'K';
    if (castlingRights & W_OOO) castle += 'Q';
    if (castlingRights & B_OO)  castle += 'k';
    if (castlingRights & B_OOO) castle += 'q';
    fen += castle.empty() ? "-" : castle;

    if (enPassantSq == NO_SQ) {
        fen += " -";
    } else {
        fen += ' ';
        fen += char('a' + fileOf(enPassantSq));
        fen += char('1' + rankOf(enPassantSq));
    }

    fen += ' ';
    fen += std::to_string(halfMoveClock);
    fen += ' ';
    fen += std::to_string(fullMoveNumber);

    return fen;
}

// ─── Castling rights update table ─────────────────────────────────────────────
// Any move touching these squares loses the corresponding castling right.
static constexpr uint8_t CASTLING_MASK[64] = {
    uint8_t(~W_OOO), 15, 15, 15, uint8_t(~(W_OO|W_OOO)), 15, 15, uint8_t(~W_OO),  // rank 1
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    uint8_t(~B_OOO), 15, 15, 15, uint8_t(~(B_OO|B_OOO)), 15, 15, uint8_t(~B_OO)   // rank 8
};

void Board::updateCastlingRights(Square from, Square to) {
    castlingRights &= CASTLING_MASK[from] & CASTLING_MASK[to];
}

// ─── Make Move ────────────────────────────────────────────────────────────────

void Board::makeMove(Move m) {
    Square   from = m.from();
    Square   to   = m.to();
    MoveFlag flag = m.flag();
    Piece    piece = squares[from];

    // Save irreversible state
    history.push_back({ enPassantSq, castlingRights,
                        static_cast<uint8_t>(halfMoveClock), squares[to] });

    // Reset en passant; will be set again below if double push
    enPassantSq = NO_SQ;

    // Half-move clock: reset on pawn move or capture
    if (typeOf(piece) == PAWN || squares[to] != EMPTY)
        halfMoveClock = 0;
    else
        ++halfMoveClock;

    switch (flag) {
        case NORMAL:
            // Standard capture is handled by movePieceQuiet overwriting squares[to]
            squares[to]   = piece;
            squares[from] = EMPTY;
            if (typeOf(piece) == KING) kingSquare[colorOf(piece)] = to;
            break;

        case DOUBLE_PUSH:
            squares[to]   = piece;
            squares[from] = EMPTY;
            // En passant target is the square the pawn skipped over
            enPassantSq = (sideToMove == WHITE)
                          ? Square(to - 8)
                          : Square(to + 8);
            break;

        case CASTLE_K: {
            // Move king
            squares[to]   = piece;
            squares[from] = EMPTY;
            kingSquare[sideToMove] = to;
            // Move rook: h1→f1 (white) or h8→f8 (black)
            Square rookFrom = (sideToMove == WHITE) ? 7  : 63;
            Square rookTo   = (sideToMove == WHITE) ? 5  : 61;
            squares[rookTo]   = squares[rookFrom];
            squares[rookFrom] = EMPTY;
            break;
        }

        case CASTLE_Q: {
            // Move king
            squares[to]   = piece;
            squares[from] = EMPTY;
            kingSquare[sideToMove] = to;
            // Move rook: a1→d1 (white) or a8→d8 (black)
            Square rookFrom = (sideToMove == WHITE) ? 0  : 56;
            Square rookTo   = (sideToMove == WHITE) ? 3  : 59;
            squares[rookTo]   = squares[rookFrom];
            squares[rookFrom] = EMPTY;
            break;
        }

        case EN_PASSANT: {
            squares[to]   = piece;
            squares[from] = EMPTY;
            // Remove the captured pawn (it's not on 'to', but one rank behind)
            Square capSq = (sideToMove == WHITE) ? Square(to - 8) : Square(to + 8);
            squares[capSq] = EMPTY;
            // Fix saved captured piece — en passant capture is on capSq, not 'to'
            history.back().capturedPiece = EMPTY;  // 'to' was empty; real cap handled
            break;
        }

        case PROMO_N:
        case PROMO_B:
        case PROMO_R:
        case PROMO_Q: {
            static const PieceType PROMO_PT[4] = { KNIGHT, BISHOP, ROOK, QUEEN };
            PieceType promoPT = PROMO_PT[flag - PROMO_N];
            squares[to]   = makePiece(sideToMove, promoPT);
            squares[from] = EMPTY;
            break;
        }
    }

    updateCastlingRights(from, to);

    if (sideToMove == BLACK) ++fullMoveNumber;
    sideToMove = ~sideToMove;
}

// ─── Unmake Move ──────────────────────────────────────────────────────────────

void Board::unmakeMove(Move m) {
    sideToMove = ~sideToMove;  // restore moving side
    if (sideToMove == BLACK) --fullMoveNumber;

    BoardState& st = history.back();
    enPassantSq    = st.enPassantSq;
    castlingRights = st.castlingRights;
    halfMoveClock  = st.halfMoveClock;
    Piece captured = st.capturedPiece;
    history.pop_back();

    Square   from = m.from();
    Square   to   = m.to();
    MoveFlag flag = m.flag();

    switch (flag) {
        case NORMAL:
        case DOUBLE_PUSH: {
            Piece movedPiece = squares[to];
            squares[from] = movedPiece;
            squares[to]   = captured;
            if (typeOf(movedPiece) == KING)
                kingSquare[sideToMove] = from;
            break;
        }

        case CASTLE_K: {
            // Restore king
            squares[from] = squares[to];
            squares[to]   = EMPTY;
            kingSquare[sideToMove] = from;
            // Restore rook
            Square rookFrom = (sideToMove == WHITE) ? 7  : 63;
            Square rookTo   = (sideToMove == WHITE) ? 5  : 61;
            squares[rookFrom] = squares[rookTo];
            squares[rookTo]   = EMPTY;
            break;
        }

        case CASTLE_Q: {
            squares[from] = squares[to];
            squares[to]   = EMPTY;
            kingSquare[sideToMove] = from;
            Square rookFrom = (sideToMove == WHITE) ? 0  : 56;
            Square rookTo   = (sideToMove == WHITE) ? 3  : 59;
            squares[rookFrom] = squares[rookTo];
            squares[rookTo]   = EMPTY;
            break;
        }

        case EN_PASSANT: {
            squares[from] = squares[to];  // restore pawn
            squares[to]   = EMPTY;
            // Restore captured pawn
            Square capSq = (sideToMove == WHITE) ? Square(to - 8) : Square(to + 8);
            squares[capSq] = makePiece(~sideToMove, PAWN);
            break;
        }

        case PROMO_N:
        case PROMO_B:
        case PROMO_R:
        case PROMO_Q: {
            // The piece on 'to' is the promoted piece; restore pawn on 'from'
            squares[from] = makePiece(sideToMove, PAWN);
            squares[to]   = captured;
            break;
        }
    }
}

// ─── Attack detection ─────────────────────────────────────────────────────────
// "Is square `sq` attacked by `byColor`?"
// Strategy: cast rays and knight jumps FROM `sq`, look for enemy attackers.

bool Board::isSquareAttacked(Square sq, Color byColor) const {
    // ── Pawn attacks ─────────────────────────────────────────────────────────
    {
        Piece enemyPawn = makePiece(byColor, PAWN);
        int f = fileOf(sq), r = rankOf(sq);
        if (byColor == WHITE) {
            // White pawns attack upward: enemy pawn would be one rank below sq
            if (r > 0) {
                if (f > 0 && squares[sq - 9] == enemyPawn) return true;
                if (f < 7 && squares[sq - 7] == enemyPawn) return true;
            }
        } else {
            // Black pawns attack downward: enemy pawn would be one rank above sq
            if (r < 7) {
                if (f > 0 && squares[sq + 7] == enemyPawn) return true;
                if (f < 7 && squares[sq + 9] == enemyPawn) return true;
            }
        }
    }

    // ── Knight attacks ────────────────────────────────────────────────────────
    {
        Piece enemyKnight = makePiece(byColor, KNIGHT);
        int f = fileOf(sq), r = rankOf(sq);
        static constexpr int DF[8] = {-2,-2,-1,-1, 1, 1, 2, 2};
        static constexpr int DR[8] = {-1, 1,-2, 2,-2, 2,-1, 1};
        for (int i = 0; i < 8; ++i) {
            int nf = f + DF[i], nr = r + DR[i];
            if (nf >= 0 && nf < 8 && nr >= 0 && nr < 8) {
                if (squares[makeSquare(nf, nr)] == enemyKnight) return true;
            }
        }
    }

    // ── King attacks ──────────────────────────────────────────────────────────
    {
        Piece enemyKing = makePiece(byColor, KING);
        int f = fileOf(sq), r = rankOf(sq);
        for (int df = -1; df <= 1; ++df)
            for (int dr = -1; dr <= 1; ++dr) {
                if (df == 0 && dr == 0) continue;
                int nf = f + df, nr = r + dr;
                if (nf >= 0 && nf < 8 && nr >= 0 && nr < 8)
                    if (squares[makeSquare(nf, nr)] == enemyKing) return true;
            }
    }

    // ── Sliding piece rays ────────────────────────────────────────────────────
    // Diagonal rays — Bishop / Queen
    {
        Piece eB = makePiece(byColor, BISHOP);
        Piece eQ = makePiece(byColor, QUEEN);
        static constexpr int DDF[4] = {-1,-1, 1, 1};
        static constexpr int DDR[4] = {-1, 1,-1, 1};
        int f = fileOf(sq), r = rankOf(sq);
        for (int d = 0; d < 4; ++d) {
            int nf = f + DDF[d], nr = r + DDR[d];
            while (nf >= 0 && nf < 8 && nr >= 0 && nr < 8) {
                Piece p = squares[makeSquare(nf, nr)];
                if (p != EMPTY) {
                    if (p == eB || p == eQ) return true;
                    break;
                }
                nf += DDF[d]; nr += DDR[d];
            }
        }
    }

    // Straight rays — Rook / Queen
    {
        Piece eR = makePiece(byColor, ROOK);
        Piece eQ = makePiece(byColor, QUEEN);
        static constexpr int SDF[4] = {-1, 1, 0, 0};
        static constexpr int SDR[4] = { 0, 0,-1, 1};
        int f = fileOf(sq), r = rankOf(sq);
        for (int d = 0; d < 4; ++d) {
            int nf = f + SDF[d], nr = r + SDR[d];
            while (nf >= 0 && nf < 8 && nr >= 0 && nr < 8) {
                Piece p = squares[makeSquare(nf, nr)];
                if (p != EMPTY) {
                    if (p == eR || p == eQ) return true;
                    break;
                }
                nf += SDF[d]; nr += SDR[d];
            }
        }
    }

    return false;
}

// ─── Legality check ───────────────────────────────────────────────────────────

bool Board::isLegal(Move m) {
    makeMove(m);
    // After moving, sideToMove has flipped — check the side that just moved
    bool legal = !isInCheck(~sideToMove);
    unmakeMove(m);
    return legal;
}
