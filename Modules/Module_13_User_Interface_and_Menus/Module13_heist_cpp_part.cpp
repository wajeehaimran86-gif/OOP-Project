// Module 13: User Interface (UI) and Menus
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 687-732: clearScreen, pauseForEnter, readLine, readChoice, askYesNo ----
void GameEngine::clearScreen() const
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void GameEngine::pauseForEnter() const
{
    cout << "\nPress Enter to continue...";
    string ignored;
    getline(cin, ignored);
}
string GameEngine::readLine()
{
    string line;
    if (!getline(cin, line))
    {
        cin.clear();
        state = GameState::Exit;
        throw InvalidInputException("Input closed, leaving the game");
    }
    return trimText(line);
}
int GameEngine::readChoice(int low, int high, const string& prompt)
{
    cout << prompt;
    string line = readLine();
    int value = 0;
    if (!parseInt(line, value) || value < low || value > high)
        throw InvalidInputException("Please enter a number from " + toText(low) +
            " to " + toText(high));
    return value;
}
bool GameEngine::askYesNo(const string& question)
{
    while (true)
    {
        cout << question << " (Y/N): ";
        string answer = toUpperCase(readLine());
        if (answer == "Y") return true;
        if (answer == "N") return false;
        cout << "Please type Y or N.\n";
    }
}

// ---- heist.cpp lines 761-768: showStatus() ----
void GameEngine::showStatus() const
{
    cout << "\nCredibility: " << detective.getCredibility()
        << " | Turns used: " << detective.getTurns() << "/" << rules.getMaxTurns() << "\n";
    cout << "Rack: ";
    evidenceRack.display();
    cout << "\nScrabble:\n" << scrabble;
}

// ---- heist.cpp lines 820-871: showMainMenu() (MenuChoice enum) ----
void GameEngine::showMainMenu()
{
    clearScreen();
    cout << "\n";
    boxBorder();
    boxLine(centerText("THE LOCKER HEIST - MAIN MENU", 50));
    boxBorder();
    boxLine("  [1] New Game");
    boxLine("  [2] View Leader/Score Board");
    boxLine("  [3] About");
    boxLine("  [4] Rules");
    boxLine("  [5] Exit");
    boxBorder();
    MenuChoice choice = (MenuChoice)readChoice(1, 5);
    switch (choice)
    {
    case MenuChoice::NewGame:
        startNewGame();
        break;
    case MenuChoice::ScoreBoard:
        if (scoreBoard == 0)
            throw FileException("No score board is connected");
        scoreBoard->display();
        pauseForEnter();
        break;
    case MenuChoice::About:
        showAbout();
        break;
    case MenuChoice::Rules:
    {
        GameRules shown;
        shown.load("rules.txt");
        clearScreen();
        cout << "\n";
        boxBorder();
        boxLine(centerText("THE RULES", 50));
        boxBorder();
        shown.display();
        cout << "\n  - Visit 7 locations: each gives a letter of Word 1.\n"
            << "  - Interview 8 people: each gives a letter of Word 2.\n"
            << "  - Both words together point to the culprit's role.\n"
            << "  - Viewing the board is free and costs no turn.\n"
            << "  - Some people only talk if your credibility is high enough.\n";
        pauseForEnter();
    }
    break;
    case MenuChoice::Exit:
        cout << "\nGoodbye, Detective.\n";
        state = GameState::Exit;
        break;
    }
}

// ---- heist.cpp lines 1020-1042: playTurn(): the Game Menu shown every turn ----
void GameEngine::playTurn()
{
    clearScreen();
    showStatus();
    cout << "\n==== Game Menu ====\n"
        << "[1] Visit a Location\n"
        << "[2] Interview a Person\n"
        << "[3] View Scrabble Board (free - no turn)\n"
        << "[4] Form a Word\n"
        << "[5] Accuse a Suspect\n"
        << "[6] Quit\n";
    cout << "\n--- TURN " << (detective.getTurns() + 1) << " ---\n";
    int choice = readChoice(1, 6);
    switch (choice)
    {
    case 1: visitLocation(); pauseForEnter(); break;
    case 2: interviewPerson(); pauseForEnter(); break;
    case 3: viewBoard(); break;
    case 4: formWord(); pauseForEnter(); break;
    case 5: accuseSuspect(); pauseForEnter(); break;
    case 6: quitGame(); break;
    }
}

// ---- heist.cpp lines 1043-1073: visitLocation(): location menu with Searched status ----
void GameEngine::visitLocation()
{
    cout << "\n====== Location Menu ======\n";
    cottage.displayMenu();
    cout << "===========================\n";
    int index = readChoice(1, cottage.getLocationCount(), "Pick: ") - 1;
    string place = cottage.getNameAt(index);
    bool again = cottage.isSearched(index);

    string question = again ? "You have already searched the " + place + ". Search again?"
        : "You have NOT searched the " + place + " yet. Search?";
    if (!askYesNo(question))
    {
        cout << "Going back to the game menu.\n";
        return;
    }
    detective.useTurn();
    Clue clue = cottage.getClueAt(index);
    if (!again)
    {
        scrabble.placeLetter(clue);
        detective.getRack(clue.clueRow).addTile(clue);
        evidenceRack.addTile(clue);
        cottage.markSearched(index);
        cout << "Letter " << clue.clueLetter << " collected at position "
            << clue.cluePosition << " of Word 1.\nLetter has been placed.\n";
    }
    else
        cout << "Letter " << clue.clueLetter << " is at position "
        << clue.cluePosition << " of Word 1 (already placed).\n";
}

// ---- heist.cpp lines 1074-1116: interviewPerson(): character menu with Interviewed status ----
void GameEngine::interviewPerson()
{
    cout << "\n====== Character Menu ======\n";
    for (int i = 0; i < people.size(); i++)
        cout << "[" << (i + 1) << "] " << *people[i] << " - "
        << (people[i]->interviewed ? "Interviewed" : "NOT Interviewed") << "\n";
    cout << "============================\n";
    int index = readChoice(1, people.size(), "Pick: ") - 1;
    Character* person = people[index];

    if (detective.getCredibility() < person->requiredCredibility())
    {
        detective.useTurn();
        throw InterviewDeniedException(person->getName() + " refuses to talk. Credibility of at least " +
            toText(person->requiredCredibility()) + " is needed (you have " +
            toText(detective.getCredibility()) + ")");
    }
    bool again = person->interviewed;
    string question = again ? "You have already interviewed " + person->getName() + ". Interview again?"
        : "You have NOT interviewed " + person->getName() + " yet. Interview?";
    if (!askYesNo(question))
    {
        cout << "Going back to the game menu.\n";
        return;
    }
    detective.useTurn();
    Clue clue = person->getClue();
    cout << "\n";
    person->display();
    cout << "\n";
    if (!again)
    {
        scrabble.placeLetter(clue);
        detective.getRack(clue.clueRow).addTile(clue);
        evidenceRack.addTile(clue);
        person->interviewed = true;
        cout << "Letter " << clue.clueLetter << " collected at position "
            << clue.cluePosition << " of Word 2.\nLetter has been placed.\n";
    }
    else
        cout << "Letter " << clue.clueLetter << " is at position "
        << clue.cluePosition << " of Word 2 (already placed).\n";
}

// ---- heist.cpp lines 1119-1130: viewBoard(): free, costs no turn ----
void GameEngine::viewBoard()
{
    TileRack& rack1 = detective.getRack(WordRow::Word1);
    TileRack& rack2 = detective.getRack(WordRow::Word2);
    cout << "\n=== Scrabble Board ===\n" << scrabble;
    cout << "\nRack 1 (locations): ";
    rack1.display();
    cout << "\nRack 2 (people)   : ";
    rack2.display();
    cout << "\nMerged clue       : " << (rack1 + rack2) << "\n";
    pauseForEnter();
}

// ---- heist.cpp lines 1226-1235: quitGame() ----
void GameEngine::quitGame()
{
    if (askYesNo("Leave this game? Your progress is lost and no score is saved"))
    {
        cout << "You left the investigation.\n";
        releaseCharacters();
        state = GameState::Menu;
        pauseForEnter();
    }
}

