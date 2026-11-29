// Module 4: Game Boards (DMA)
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 425-530: Cottage and Scrabble implementations (deep copy, place/reveal letter, checks) ----
Cottage::Cottage() : locations(LOCATION_COUNT) {}
Cottage::Cottage(const Cottage& other) : locations(other.locations) {}
Cottage& Cottage::operator=(const Cottage& other)
{
    if (this != &other)
        locations = other.locations;
    return *this;
}
Cottage::~Cottage() {}

void Cottage::addLocation(const Location& loc) { locations.add(loc); }
int Cottage::getLocationCount() const { return locations.size(); }
bool Cottage::isSearched(int index) const { return locations[index].locSearchFlag; }
void Cottage::markSearched(int index) { locations[index].locSearchFlag = true; }
Clue Cottage::getClueAt(int index) const
{
    const Location& loc = locations[index];
    return Clue(loc.letterClueLoc, loc.boardPosLoc, loc.locRow);
}
string Cottage::getNameAt(int index) const { return prettyName(locations[index].locName); }
void Cottage::displayMenu() const
{
    for (int i = 0; i < locations.size(); i++)
        cout << "[" << (i + 1) << "] " << locations[i] << "\n";
}
Scrabble::Scrabble() : row1(WORD1_LENGTH), row2(WORD2_LENGTH), target1(""), target2("")
{
    row1.fill(WORD1_LENGTH);
    row2.fill(WORD2_LENGTH);
}
Scrabble::Scrabble(const Scrabble& other)
    : row1(other.row1), row2(other.row2), target1(other.target1), target2(other.target2) {
}
Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if (this != &other)
    {
        row1 = other.row1;
        row2 = other.row2;
        target1 = other.target1;
        target2 = other.target2;
    }
    return *this;
}
Scrabble::~Scrabble() {}
DynamicArray<Tile>& Scrabble::rowFor(WordRow row)
{
    return (row == WordRow::Word1) ? row1 : row2;
}
const DynamicArray<Tile>& Scrabble::rowFor(WordRow row) const
{
    return (row == WordRow::Word1) ? row1 : row2;
}
void Scrabble::setTargetWords(const string& w1, const string& w2)
{
    if ((int)w1.size() != WORD1_LENGTH || (int)w2.size() != WORD2_LENGTH)
        throw FileException("clue.txt words must have 7 and 8 letters");
    target1 = toUpperCase(w1);
    target2 = toUpperCase(w2);
    row1.fill(WORD1_LENGTH);
    row2.fill(WORD2_LENGTH);
}
void Scrabble::placeLetter(const Clue& clue)
{
    DynamicArray<Tile>& row = rowFor(clue.clueRow);
    int index = clue.cluePosition - 1;
    if (index < 0 || index >= row.size())
        throw InvalidPositionException("Position " + toText(clue.cluePosition) +
            " does not exist on this word");
    if (row[index].filled)
        throw SlotFilledException("Position " + toText(clue.cluePosition) +
            " is already filled");
    const string& target = (clue.clueRow == WordRow::Word1) ? target1 : target2;
    if (!target.empty())
    {
        Tile expected(target[index], false);
        Tile given(clue.clueLetter, false);
        if (!(expected == given))
            throw InvalidWordException(string("Letter ") + clue.clueLetter +
                " does not fit position " + toText(clue.cluePosition));
    }
    row[index] = Tile(clue.clueLetter, true);
}
bool Scrabble::isRowComplete(WordRow row) const
{
    const DynamicArray<Tile>& r = rowFor(row);
    for (int i = 0; i < r.size(); i++)
        if (!r[i].filled)
            return false;
    return true;
}
string Scrabble::getRowText(WordRow row) const
{
    const DynamicArray<Tile>& r = rowFor(row);
    string text = "";
    for (int i = 0; i < r.size(); i++)
        text += r[i].filled ? r[i].tileLetter : '_';
    return text;
}
bool Scrabble::checkWord(WordRow row, const string& guess) const
{
    const string& target = (row == WordRow::Word1) ? target1 : target2;
    return isRowComplete(row) && toUpperCase(guess) == target;
}

void Scrabble::display() const { cout << *this; }

