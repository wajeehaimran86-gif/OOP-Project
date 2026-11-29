// Module 14: Completion Conditions
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 1134-1175: formWord(): word formation, -10 per wrong word ----
void GameEngine::formWord()
{
    cout << "\n=== Form a Word ===\n";
    for (int i = 1; i <= 2; i++)
    {
        WordRow row = (i == 1) ? WordRow::Word1 : WordRow::Word2;
        string status = detective.hasSolved(row) ? "SOLVED"
            : (scrabble.isRowComplete(row) ? "ready to form" : "incomplete");
        cout << "[" << i << "] Word " << i << " (" << status << ")\n";
    }
    int pick = readChoice(1, 2, "Pick: ");
    WordRow row = (pick == 1) ? WordRow::Word1 : WordRow::Word2;
    if (detective.hasSolved(row))
    {
        cout << "You have already solved this word.\n";
        return;
    }
    if (!scrabble.isRowComplete(row))
        throw RowIncompleteException("Word " + toText(pick) + " is not complete yet");

    while (true)
    {
        detective.useTurn();
        cout << "Type the word: ";
        string guess = toUpperCase(readLine());
        if (scrabble.checkWord(row, guess))
        {
            detective.setSolvedWord(row, guess);
            cout << "Correct! Word " << pick << " is " << guess << ".\n";
            break;
        }
        detective.loseCredibility(rules.getWrongWordPenalty());
        cout << "Wrong word! -" << rules.getWrongWordPenalty() << " credibility (now "
            << detective.getCredibility() << ")\n";
        if (detective.getCredibility() <= 0 || detective.getTurns() >= rules.getMaxTurns())
            return;
        if (!askYesNo("Try again?"))
            return;
    }
    if (detective.hasSolvedBoth())
        revealCulprit();
}

// ---- heist.cpp lines 1176-1199: revealCulprit(): finds culprit from clue.txt ----
void GameEngine::revealCulprit()
{
    for (int i = 0; i < profiles.size(); i++)
    {
        if (profiles[i].word1 == detective.getSolvedWord(WordRow::Word1) &&
            profiles[i].word2 == detective.getSolvedWord(WordRow::Word2))
        {
            string nationality = "";
            string name = "";
            for (int k = 0; k < people.size(); k++)
                if (people[k]->getRole() == profiles[i].role)
                {
                    nationality = people[k]->getNationality();
                    name = people[k]->getName();
                }
            cout << "\nBoth words solved:\n " << profiles[i].word1 << " + " << profiles[i].word2
                << " = " << nationality << " -> " << profiles[i].role << " is the culprit!\n"
                << "Now accuse " << name << " from the game menu.\n";
            culpritRevealed = true;
            return;
        }
    }
    throw InvalidWordException("The solved words do not match any profile in clue.txt");
}

// ---- heist.cpp lines 1200-1225: accuseSuspect(): win / wrong accusation ----
void GameEngine::accuseSuspect()
{
    if (!culpritRevealed)
        throw EvidenceMissingException("Solve both words before accusing someone");
    cout << "\n=== Accuse a Suspect ===\n";
    int suspectIndex[8];
    int shown = 0;
    for (int i = 0; i < people.size(); i++)
        if (people[i]->getRole() != "Victim")
        {
            suspectIndex[shown] = i;
            shown++;
            cout << "[" << shown << "] " << *people[i] << "\n";
        }
    int pick = readChoice(1, shown, "Accuse: ") - 1;
    Character* suspect = people[suspectIndex[pick]];
    detective.useTurn();
    cout << "Accuse: " << suspect->getName() << " (" << suspect->getRole() << ")\n";
    if (suspect->isCulprit)
    {
        cout << suspect->getName() << " is the culprit!\n";
        state = GameState::Won;
    }
    else
        throw WrongAccusationException(suspect->getName() + " is innocent");
}

// ---- heist.cpp lines 1236-1242: checkEndConditions(): credibility zero or turns exhausted ----
void GameEngine::checkEndConditions()
{
    if (state != GameState::Playing)
        return;
    if (detective.getCredibility() <= 0 || detective.getTurns() >= rules.getMaxTurns())
        state = GameState::Lost;
}

// ---- heist.cpp lines 1243-1284: finishGame(): WIN/LOSE screen and score board append ----
void GameEngine::finishGame()
{
    bool won = (state == GameState::Won);
    state = GameState::Menu;
    string culpritRole = profiles[culpritProfile].role;
    string culpritName = "";
    for (int i = 0; i < people.size(); i++)
        if (people[i]->isCulprit)
            culpritName = people[i]->getName();
    int turnsLeft = rules.getMaxTurns() - detective.getTurns();
    if (turnsLeft < 0)
        turnsLeft = 0;

    clearScreen();
    cout << "\n";
    boxBorder();
    boxLine(centerText(detective.getName() + (won ? " WIN!" : " LOSE!"), 50));
    boxLine("Credibility: " + toText(detective.getCredibility()) +
        "  |  Turns used: " + toText(detective.getTurns()));
    boxLine("Culprit: " + culpritRole + " " + culpritName);
    boxBorder();
    if (!won)
    {
        if (detective.getCredibility() <= 0)
            cout << "Your credibility ran out.\n";
        else
            cout << "You ran out of turns.\n";
    }

    string roleForFile = culpritRole;
    for (size_t i = 0; i < roleForFile.size(); i++)
        if (roleForFile[i] == ' ')
            roleForFile[i] = '_';
    if (scoreBoard != 0)
    {
        scoreBoard->addScore(detective.getName(), won ? "WIN" : "LOSE",
            detective.getCredibility(), turnsLeft, roleForFile, todayDate());
        cout << "Your result was saved on the score board.\n";
    }
    releaseCharacters();
    pauseForEnter();
}

