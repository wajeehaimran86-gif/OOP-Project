// Module 2: Game Initialization
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 733-760: showTitle() and showAbout() (reads about.txt) ----
void GameEngine::showTitle() const
{
    clearScreen();
    cout << "\n";
    boxBorder();
    boxLine("");
    boxLine(centerText("T H E   L O C K E R   H E I S T", 50));
    boxLine(centerText("A detective game backed by OOP", 50));
    boxLine("");
    boxBorder();
    boxLine("A party at a wealthy owner's cottage ended with a");
    boxLine("robbed locker hidden behind a bookshelf in the");
    boxLine("Study Room. Eight people were present and one of");
    boxLine("them is the culprit. The owner's PA hired YOU.");
    boxBorder();
    pauseForEnter();
}
void GameEngine::showAbout() const
{
    ifstream in("about.txt");
    if (!in)
        throw FileException("about.txt not found");
    clearScreen();
    string line;
    while (getline(in, line))
        cout << line << "\n";
    pauseForEnter();
}

// ---- heist.cpp lines 872-899: startNewGame(): rules, fresh Detective/Cottage/Scrabble, random culprit ----
void GameEngine::startNewGame()
{
    clearScreen();
    cout << "\n";
    boxBorder();
    boxLine(centerText("THE LOCKER HEIST - NEW GAME", 50));
    boxBorder();

    rules.load("rules.txt");
    chooseDetectiveName();
    releaseCharacters();
    cottage = Cottage();
    scrabble = Scrabble();
    evidenceRack = TileRack(Cottage::LOCATION_COUNT + 8);
    culpritRevealed = false;

    loadClueFile();
    culpritProfile = rand() % profiles.size();
    Location::letterColumn = culpritProfile;
    loadLocationFile();
    loadCharacterFile();
    scrabble.setTargetWords(profiles[culpritProfile].word1, profiles[culpritProfile].word2);

    cout << "\nA culprit has been secretly chosen. The game begins!\n\n";
    rules.display();
    pauseForEnter();
    state = GameState::Playing;
}

// ---- heist.cpp lines 900-933: chooseDetectiveName(): non-empty name, underscore/dot instead of space ----
void GameEngine::chooseDetectiveName()
{
    string name;
    while (true)
    {
        cout << "Enter detective name: ";
        string input = readLine();
        if (input.empty())
        {
            cout << "The name cannot be empty.\n";
            continue;
        }
        if (input.find(' ') != string::npos)
        {
            cout << "Spaces are not allowed in the name.\n"
                << "Replace each space with [U] underscore (_) or [D] dot (.): ";
            string answer = toUpperCase(readLine());
            char replacement = 0;
            if (answer == "U") replacement = '_';
            else if (answer == "D") replacement = '.';
            else
            {
                cout << "Please type U or D.\n";
                continue;
            }
            for (size_t i = 0; i < input.size(); i++)
                if (input[i] == ' ')
                    input[i] = replacement;
        }
        name = input;
        break;
    }
    detective.resetFor(name, rules.getStartingCredibility());
}

// ---- heist.cpp lines 976-1019: loadCharacterFile(): reads characters.txt and sets isCulprit ----
void GameEngine::loadCharacterFile()
{
    ifstream in("characters.txt");
    if (!in)
        throw FileException("characters.txt not found");
    string line;
    getline(in, line);
    while (getline(in, line))
    {
        line = trimText(line);
        if (line.empty())
            continue;
        string parts[14];
        int position = 0;
        if (splitLine(line, '|', parts, 14) < 12 || !parseInt(parts[3], position) ||
            position < 1 || position > Scrabble::WORD2_LENGTH ||
            parts[4 + culpritProfile].empty())
            throw FileException("characters.txt is corrupted");

        string role = parts[1];
        Clue clue((char)toupper((unsigned char)parts[4 + culpritProfile][0]), position, WordRow::Word2);
        Character* person = 0;
        if (role == "Victim") person = new Victim(parts[0], parts[2], clue);
        else if (role == "Cook") person = new Cook(parts[0], parts[2], clue);
        else if (role == "Guard") person = new Guard(parts[0], parts[2], clue);
        else if (role == "Servant") person = new Servant(parts[0], parts[2], clue);
        else if (role == "Child") person = new OwnerChild(parts[0], parts[2], clue);
        else if (role == "Partner 1" || role == "Partner 2") person = new Partner(parts[0], role, parts[2], clue);
        else if (role == "PA") person = new PA(parts[0], parts[2], clue);
        else throw FileException("characters.txt has an unknown role: " + role);
        people.add(person);
    }
    if (people.size() != 8)
        throw FileException("characters.txt must contain 8 people (victim and 7 suspects)");
    bool culpritFound = false;
    for (int i = 0; i < people.size(); i++)
        if (people[i]->characterRole == profiles[culpritProfile].role)
        {
            people[i]->isCulprit = true;
            culpritFound = true;
        }
    if (!culpritFound)
        throw FileException("characters.txt has nobody with the role " + profiles[culpritProfile].role);
}

