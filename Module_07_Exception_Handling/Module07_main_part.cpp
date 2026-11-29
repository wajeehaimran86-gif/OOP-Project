// Module 7: Exception Handling
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- main.cpp lines 1-24: main.cpp - exceptions are caught in main() ----
#include "heist.h"

int main()
{
    ScoreBoard board("leader/scoreBoard.txt");
    GameEngine& engine = GameEngine::getInstance();
    engine.setScoreBoard(&board);

    bool finished = false;
    while (!finished)
    {
        try
        {
            engine.run();
            finished = true;
        }
        catch (const GameException& error)
        {
            cout << "\n" << error.what() << "\n";
            engine.handleException(error);
        }
    }
    return 0;
}

