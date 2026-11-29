// Module 10: Class Relationships
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 665-672: GameEngine constructor building the composed objects ----
GameEngine::GameEngine()
    : state(GameState::Menu), rules(), detective(), cottage(), scrabble(),
    evidenceRack(Cottage::LOCATION_COUNT + 8), scoreBoard(0), people(8),
    profiles(7), culpritProfile(0), culpritRevealed(false), titleShown(false)
{
    srand((unsigned)time(0));
}


