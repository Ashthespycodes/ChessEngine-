#pragma once

#include "game.h"
#include <memory>

struct GUIImpl;   // SFML types live only in gui.cpp

// ─── GUI ──────────────────────────────────────────────────────────────────────
class GUI {
public:
    explicit GUI(Game& game);
    ~GUI();

    void run();

private:
    Game& game;
    std::unique_ptr<GUIImpl> impl;
};
