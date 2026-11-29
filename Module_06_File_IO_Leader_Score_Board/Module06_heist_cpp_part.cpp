// Module 6: File I/O, and Leader/Score Board
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 546-664: GameRules::load (rules.txt) and ScoreBoard add/display (leader/scoreBoard.txt) ----
GameRules::GameRules() { useDefaults(); }
void GameRules::useDefaults()
{
    maxTurns = 25;
    startingCredibility = 100;
    wrongTurnPenalty = 5;
    wrongWordPenalty = 10;
    winCondition = "Accuse_Correct_Culprit";
    loseCondition = "Credibility_Zero_Or_Turns_Exhausted";
    loadedFromFile = false;
}
void GameRules::load(const string& fileName)
{
    useDefaults();
    ifstream in(fileName.c_str());
    if (!in)
        return;
    int turns = 0, credibility = 0, turnPenalty = 0, wordPenalty = 0;
    string win = winCondition, lose = loseCondition;
    int found = 0;
    string line;
    while (getline(in, line))
    {
        line = trimText(line);
        if (line.empty())
            continue;
        size_t equals = line.find('=');
        if (equals == string::npos)
            return;
        string key = trimText(line.substr(0, equals));
        string value = trimText(line.substr(equals + 1));
        int number = 0;
        if (key == "Max_Turns" || key == "Starting_Credibility" ||
            key == "Every_Wrong_Turn" || key == "Every_Wrong_Word")
        {
            if (!parseInt(value, number))
                return;
            if (number < 0) number = -number;
            if (key == "Max_Turns") turns = number;
            else if (key == "Starting_Credibility") credibility = number;
            else if (key == "Every_Wrong_Turn") turnPenalty = number;
            else wordPenalty = number;
            found++;
        }
        else if (key == "Win_Condition") win = value;
        else if (key == "Lose_Condition") lose = value;
    }
    if (found != 4 || turns < 1 || credibility < 1)
        return;
    maxTurns = turns;
    startingCredibility = credibility;
    wrongTurnPenalty = turnPenalty;
    wrongWordPenalty = wordPenalty;
    winCondition = win;
    loseCondition = lose;
    loadedFromFile = true;
}
void GameRules::display() const
{
    cout << "  Maximum turns        : " << maxTurns << "\n"
        << "  Starting credibility : " << startingCredibility << "\n"
        << "  Every wrong turn     : -" << wrongTurnPenalty << "\n"
        << "  Every wrong word     : -" << wrongWordPenalty << "\n"
        << "  Win condition        : " << prettyName(winCondition) << "\n"
        << "  Lose condition       : " << prettyName(loseCondition) << "\n";
    if (!loadedFromFile)
        cout << "  (rules.txt was missing or corrupted, default rules are used)\n";
}
int GameRules::getMaxTurns() const { return maxTurns; }
int GameRules::getStartingCredibility() const { return startingCredibility; }
int GameRules::getWrongTurnPenalty() const { return wrongTurnPenalty; }
int GameRules::getWrongWordPenalty() const { return wrongWordPenalty; }
ScoreBoard::ScoreBoard(const string& file) : fileName(file) {}
void ScoreBoard::addScore(const string& detective, const string& result, int credibility,
    int turnsLeft, const string& culprit, const string& date)
{
    bool exists = false;
    {
        ifstream test(fileName.c_str());
        exists = test.good();
    }
    ofstream out(fileName.c_str(), ios::app);
    if (!out)
        throw FileException("Cannot write to " + fileName);
    if (!exists)
        out << "Detective|Result|Credibility|Turns_Left|Culprit|Date\n";
    out << detective << "|" << result << "|" << credibility << "|"
        << twoDigits(turnsLeft) << "|" << culprit << "|" << date << "\n";
}
void ScoreBoard::display() const
{
    ifstream in(fileName.c_str());
    if (!in)
        throw FileException(fileName + " not found");
    cout << "\n";
    boxBorder();
    boxLine(centerText("LEADER / SCORE BOARD", 50));
    boxBorder();
    string line;
    int lineNumber = 0;
    int shown = 0;
    while (getline(in, line))
    {
        lineNumber++;
        line = trimText(line);
        if (line.empty())
            continue;
        string parts[6];
        if (splitLine(line, '|', parts, 6) != 6)
            throw FileException(fileName + " is corrupted at line " + toText(lineNumber));
        cout << padRight(parts[0], 18) << padRight(parts[1], 8) << padRight(parts[2], 12)
            << padRight(parts[3], 11) << padRight(parts[4], 12) << parts[5] << "\n";
        shown++;
        if (lineNumber == 1)
            cout << string(70, '-') << "\n";
    }
    if (shown <= 1)
        cout << "(no games have been played yet)\n";
}

// ---- heist.cpp lines 934-975: loadClueFile() and loadLocationFile() ----
void GameEngine::loadClueFile()
{
    ifstream in("clue.txt");
    if (!in)
        throw FileException("clue.txt not found");
    profiles.clear();
    string line;
    getline(in, line);
    while (getline(in, line))
    {
        line = trimText(line);
        if (line.empty())
            continue;
        string parts[4];
        if (splitLine(line, '|', parts, 4) != 3 || parts[0].empty())
            throw FileException("clue.txt is corrupted");
        ClueProfile profile;
        profile.role = parts[0];
        profile.word1 = toUpperCase(parts[1]);
        profile.word2 = toUpperCase(parts[2]);
        profiles.add(profile);
    }
    if (profiles.size() != 7)
        throw FileException("clue.txt must contain exactly 7 culprit profiles");
}
void GameEngine::loadLocationFile()
{
    ifstream in("locations.txt");
    if (!in)
        throw FileException("locations.txt not found");
    string header;
    getline(in, header);
    Location loc;
    int loaded = 0;
    while (loaded < Cottage::LOCATION_COUNT && (in >> loc))
    {
        cottage.addLocation(loc);
        loaded++;
    }
    if (loaded != Cottage::LOCATION_COUNT)
        throw FileException("locations.txt is corrupted (7 locations are needed)");
}

// ---- heist.cpp lines 976-1019: loadCharacterFile() ----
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

