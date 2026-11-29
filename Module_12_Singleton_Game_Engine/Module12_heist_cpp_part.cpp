// Module 12: Singleton Game Engine
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 665-686: Constructor, destructor, getInstance(), setScoreBoard(), releaseCharacters() ----
GameEngine::GameEngine()
    : state(GameState::Menu), rules(), detective(), cottage(), scrabble(),
    evidenceRack(Cottage::LOCATION_COUNT + 8), scoreBoard(0), people(8),
    profiles(7), culpritProfile(0), culpritRevealed(false), titleShown(false)
{
    srand((unsigned)time(0));
}

GameEngine::~GameEngine() { releaseCharacters(); }
GameEngine& GameEngine::getInstance()
{
    static GameEngine instance;
    return instance;
}

void GameEngine::setScoreBoard(ScoreBoard* board) { scoreBoard = board; }
void GameEngine::releaseCharacters()
{
    for (int i = 0; i < people.size(); i++)
        delete people[i];
    people.clear();
}

// ---- heist.cpp lines 769-795: GameEngine::run() state machine ----
void GameEngine::run()
{
    if (!titleShown)
    {
        titleShown = true;
        showTitle();
    }
    while (state != GameState::Exit)
    {
        switch (state)
        {
        case GameState::Menu:
            showMainMenu();
            break;
        case GameState::Playing:
            playTurn();
            checkEndConditions();
            break;
        case GameState::Won:
        case GameState::Lost:
            finishGame();
            break;
        default:
            break;
        }
    }
}

