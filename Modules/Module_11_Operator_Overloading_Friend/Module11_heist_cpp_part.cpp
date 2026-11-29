// Module 11: Operator Overloading and Concept of Friend
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 124-170: Tile and Location << / >> operators ----
int Location::letterColumn = 0;
ostream& operator<<(ostream& os, const Tile& tile)
{
    os << "[" << (tile.filled ? tile.tileLetter : ' ') << "]";
    return os;
}
istream& operator>>(istream& is, Tile& tile)
{
    char letter;
    if (is >> letter)
    {
        tile.tileLetter = (char)toupper((unsigned char)letter);
        tile.filled = true;
    }
    return is;
}
ostream& operator<<(ostream& os, const Location& loc)
{
    os << prettyName(loc.locName) << " - " << (loc.locSearchFlag ? "Searched" : "NOT Searched");
    return os;
}
istream& operator>>(istream& is, Location& loc)
{
    string line;
    while (getline(is, line))
    {
        line = trimText(line);
        if (line.empty())
            continue;
        string parts[12];
        int fields = splitLine(line, '|', parts, 12);
        int column = 2 + Location::letterColumn;
        int position = 0;
        if (fields < 9 || !parseInt(parts[1], position) || parts[column].empty())
        {
            is.setstate(ios::failbit);
            return is;
        }
        loc.locName = parts[0];
        loc.boardPosLoc = position;
        loc.letterClueLoc = (char)toupper((unsigned char)parts[column][0]);
        loc.locRow = WordRow::Word1;
        loc.locSearchFlag = false;
        return is;
    }
    return is;
}

// ---- heist.cpp lines 231-234: TileRack::operator+ (merge both racks with a space) ----
string TileRack::operator+(const TileRack& other) const
{
    return toSlotString() + " " + other.toSlotString();
}

// ---- heist.cpp lines 247-251: Character operator<< ----
ostream& operator<<(ostream& os, const Character& c)
{
    os << c.characterName << " (" << c.characterRole << ", " << c.nationality << ")";
    return os;
}

// ---- heist.cpp lines 531-545: Scrabble operator<< ----
ostream& operator<<(ostream& os, const Scrabble& board)
{
    os << " Word 1: ";
    for (int i = 0; i < board.row1.size(); i++)
        os << board.row1[i] << " ";
    if (board.isRowComplete(WordRow::Word1))
        os << " COMPLETE";
    os << "\n Word 2: ";
    for (int i = 0; i < board.row2.size(); i++)
        os << board.row2[i] << " ";
    if (board.isRowComplete(WordRow::Word2))
        os << " COMPLETE";
    os << "\n";
    return os;
}

// ---- heist.cpp lines 1119-1130: operator+ in use inside viewBoard() ----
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

