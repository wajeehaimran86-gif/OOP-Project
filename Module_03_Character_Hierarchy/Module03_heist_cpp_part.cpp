// Module 3: Character Hierarchy
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 235-246: Character constructor / destructor / getters ----
Character::Character(const string& name, const string& role, const string& nation)
    : characterName(name), characterRole(role), nationality(nation),
    isCulprit(false), interviewed(false) {
}

Character::~Character() {}
Clue Character::getClue() const { return Clue(); }
int Character::requiredCredibility() const { return 0; }

string Character::getName() const { return characterName; }
string Character::getRole() const { return characterRole; }
string Character::getNationality() const { return nationality; }

// ---- heist.cpp lines 252-424: Constructors, credibility limits and display() of every derived class ----
Victim::Victim(const string& name, const string& nation, const Clue& clue)
    : Character(name, "Victim", nation), clueRowChar(clue.clueRow),
    letterClueChar(clue.clueLetter), boardPosChar(clue.cluePosition) {
}
void Victim::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Business Owner (the victim)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Not a suspect, but knows the house well.\n";
}
Clue Victim::getClue() const { return Clue(letterClueChar, boardPosChar, clueRowChar); }
int Victim::requiredCredibility() const { return 80; }
Suspect::Suspect(const string& name, const string& role, const string& nation, const Clue& clue)
    : Character(name, role, nation), clueRowChar(clue.clueRow),
    letterClueChar(clue.clueLetter), boardPosChar(clue.cluePosition) {
}

Clue Suspect::getClue() const { return Clue(letterClueChar, boardPosChar, clueRowChar); }

BusinessRelations::BusinessRelations(const string& name, const string& role,
    const string& nation, const Clue& clue)
    : Suspect(name, role, nation, clue) {
}

CloseRelations::CloseRelations(const string& name, const string& role,
    const string& nation, const Clue& clue)
    : Suspect(name, role, nation, clue) {
}

HouseHelp::HouseHelp(const string& name, const string& role,
    const string& nation, const Clue& clue)
    : Suspect(name, role, nation, clue) {
}
Partner::Partner(const string& name, const string& role, const string& nation, const Clue& clue)
    : Suspect(name, role, nation, clue), BusinessRelations(name, role, nation, clue) {
}
void Partner::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : " << characterRole << " (Business Relation)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Business partner of the owner.\n";
}
int Partner::requiredCredibility() const { return 50; }
PA::PA(const string& name, const string& nation, const Clue& clue)
    : Suspect(name, "PA", nation, clue),
    BusinessRelations(name, "PA", nation, clue),
    CloseRelations(name, "PA", nation, clue) {
}
void PA::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Personal Assistant (Business + Close Relation)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Right hand of the owner and knows the secrets.\n";
}
int PA::requiredCredibility() const { return 35; }
Cook::Cook(const string& name, const string& nation, const Clue& clue)
    : HouseHelp(name, "Cook", nation, clue) {
}
void Cook::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Cook (House Help)\n"
        << "  Nationality: " << nationality << "\n";
}



Guard::Guard(const string& name, const string& nation, const Clue& clue)
    : HouseHelp(name, "Guard", nation, clue) {
}


void Guard::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Guard (House Help)\n"
        << "  Nationality: " << nationality << "\n";
}



Servant::Servant(const string& name, const string& nation, const Clue& clue)
    : HouseHelp(name, "Servant", nation, clue) {
}


void Servant::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Servant (House Help)\n"
        << "  Nationality: " << nationality << "\n";
}


OwnerChild::OwnerChild(const string& name, const string& nation, const Clue& clue)
    : Suspect(name, "Child", nation, clue), CloseRelations(name, "Child", nation, clue) {
}


void OwnerChild::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Owner's teenage child (Close Relation)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Aged 15-19 and panicked.\n";
}
int OwnerChild::requiredCredibility() const { return 75; }


Detective::Detective(const string& name, int startCredibility)
    : Character(name, "Detective", "Unknown"), credibility(startCredibility),
    turns(0), rackWord1(Scrabble::WORD1_LENGTH), rackWord2(Scrabble::WORD2_LENGTH),
    solvedWord1(""), solvedWord2("") {
}



void Detective::display() const
{
    cout << "  Detective  : " << characterName << "\n"
        << "  Credibility: " << credibility << "\n"
        << "  Turns used : " << turns << "\n";
}


void Detective::resetFor(const string& name, int startCredibility)
{
    characterName = name;
    credibility = startCredibility;
    turns = 0;
    rackWord1.clear();
    rackWord2.clear();
    solvedWord1 = "";
    solvedWord2 = "";
}

int Detective::getCredibility() const { return credibility; }
int Detective::getTurns() const { return turns; }


void Detective::loseCredibility(int amount)
{
    credibility -= amount;
    if (credibility < 0)
        credibility = 0;
}


void Detective::useTurn() { turns++; }



TileRack& Detective::getRack(WordRow row)
{
    return (row == WordRow::Word1) ? rackWord1 : rackWord2;
}
void Detective::setSolvedWord(WordRow row, const string& word)
{
    if (row == WordRow::Word1) solvedWord1 = word;
    else solvedWord2 = word;
}
bool Detective::hasSolved(WordRow row) const
{
    return (row == WordRow::Word1) ? !solvedWord1.empty() : !solvedWord2.empty();
}
bool Detective::hasSolvedBoth() const { return !solvedWord1.empty() && !solvedWord2.empty(); }
string Detective::getSolvedWord(WordRow row) const
{
    return (row == WordRow::Word1) ? solvedWord1 : solvedWord2;
}

