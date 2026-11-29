// Module 7: Exception Handling
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 796-814: GameEngine::handleException() ----
void GameEngine::handleException(const GameException& error)
{
    if (state == GameState::Exit)
        return;
    if (error.abortsGame())
    {
        releaseCharacters();
        state = GameState::Menu;
        cout << "The game could not continue. Returning to the main menu.\n";
    }
    else if (state == GameState::Playing && error.penalizesPlayer())
    {
        detective.loseCredibility(rules.getWrongTurnPenalty());
        cout << "Wrong step! -" << rules.getWrongTurnPenalty()
            << " credibility (now " << detective.getCredibility() << ")\n";
        checkEndConditions();
    }
    pauseForEnter();
}

