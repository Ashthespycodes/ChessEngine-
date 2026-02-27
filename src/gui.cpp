#include "gui.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

// ─── Constants ────────────────────────────────────────────────────────────────
static constexpr int SQUARE   = 80;
static constexpr int OFFSET   = 40;
static constexpr int WIN_SIZE = SQUARE * 8 + OFFSET * 2;

static const sf::Color LIGHT_SQ  { 240, 217, 181 };
static const sf::Color DARK_SQ   { 181, 136,  99 };
static const sf::Color BORDER_BG {  40,  40,  40 };

// ─── Implementation (holds all SFML objects) ──────────────────────────────────
struct GUIImpl {
    sf::RenderWindow window;
    sf::Font         font;
    bool             fontLoaded = false;

    GUIImpl()
        : window(sf::VideoMode(WIN_SIZE, WIN_SIZE), "Chess Engine 1.0",
                 sf::Style::Titlebar | sf::Style::Close)
    {
        window.setFramerateLimit(60);
        static const std::vector<std::string> FONTS = {
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/calibri.ttf",
            "C:/Windows/Fonts/cour.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        };
        for (const auto& f : FONTS)
            if (font.loadFromFile(f)) { fontLoaded = true; break; }
    }
};

// ─── Static drawing helpers (fully contained in this TU) ─────────────────────

static char pieceChar(PieceType pt) {
    switch (pt) {
        case KING:   return 'K';
        case QUEEN:  return 'Q';
        case ROOK:   return 'R';
        case BISHOP: return 'B';
        case KNIGHT: return 'N';
        case PAWN:   return 'P';
        default:     return '?';
    }
}

static void drawBoard(sf::RenderWindow& window) {
    sf::RectangleShape sq(sf::Vector2f(SQUARE, SQUARE));
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            sq.setFillColor((row + col) % 2 == 0 ? LIGHT_SQ : DARK_SQ);
            sq.setPosition(
                static_cast<float>(OFFSET + col * SQUARE),
                static_cast<float>(OFFSET + row * SQUARE));
            window.draw(sq);
        }
    }
}

static void drawPieces(sf::RenderWindow& window, const Board& b, sf::Font& font) {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            int    rank = 7 - row;
            Square sq   = makeSquare(col, rank);
            Piece  p    = b.pieceAt(sq);
            if (p == EMPTY) continue;

            sf::Text text;
            text.setFont(font);
            text.setString(std::string(1, pieceChar(typeOf(p))));
            text.setCharacterSize(SQUARE - 16);

            if (colorOf(p) == WHITE) {
                text.setFillColor(sf::Color(255, 255, 255));
                text.setOutlineColor(sf::Color(50, 50, 50));
            } else {
                text.setFillColor(sf::Color(30, 30, 30));
                text.setOutlineColor(sf::Color(220, 220, 220));
            }
            text.setOutlineThickness(1.5f);

            sf::FloatRect bounds = text.getLocalBounds();
            text.setOrigin(bounds.left + bounds.width  / 2.f,
                           bounds.top  + bounds.height / 2.f);
            text.setPosition(
                static_cast<float>(OFFSET + col * SQUARE + SQUARE / 2),
                static_cast<float>(OFFSET + row * SQUARE + SQUARE / 2));
            window.draw(text);
        }
    }
}

static void drawCoordinates(sf::RenderWindow& window, sf::Font& font) {
    static const char FILES[] = "abcdefgh";
    static const char RANKS[] = "87654321";

    sf::Text label;
    label.setFont(font);
    label.setCharacterSize(14);
    label.setFillColor(sf::Color(200, 200, 200));

    for (int i = 0; i < 8; ++i) {
        label.setString(std::string(1, FILES[i]));
        label.setPosition(
            static_cast<float>(OFFSET + i * SQUARE + SQUARE / 2 - 5),
            static_cast<float>(OFFSET + 8 * SQUARE + 8));
        window.draw(label);

        label.setString(std::string(1, RANKS[i]));
        label.setPosition(
            static_cast<float>(OFFSET - 20),
            static_cast<float>(OFFSET + i * SQUARE + SQUARE / 2 - 8));
        window.draw(label);
    }
}

// ─── GUI public methods ───────────────────────────────────────────────────────

GUI::GUI(Game& game)
    : game(game)
    , impl(std::make_unique<GUIImpl>())
{}

GUI::~GUI() = default;

void GUI::run() {
    sf::RenderWindow& window = impl->window;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::Escape)
                window.close();
        }

        window.clear(BORDER_BG);
        drawBoard(window);
        if (impl->fontLoaded) {
            drawPieces(window, game.board(), impl->font);
            drawCoordinates(window, impl->font);
        }
        window.display();
    }
}
