// Module 9: Abstract Character and Polymorphism
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 256-263: Victim::display override ----
void Victim::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Business Owner (the victim)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Not a suspect, but knows the house well.\n";
}
Clue Victim::getClue() const { return Clue(letterClueChar, boardPosChar, clueRowChar); }

// ---- heist.cpp lines 289-296: Partner::display override ----
void Partner::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : " << characterRole << " (Business Relation)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Business partner of the owner.\n";
}
int Partner::requiredCredibility() const { return 50; }

// ---- heist.cpp lines 302-309: PA::display override ----
void PA::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Personal Assistant (Business + Close Relation)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Right hand of the owner and knows the secrets.\n";
}
int PA::requiredCredibility() const { return 35; }

// ---- heist.cpp lines 313-318: Cook::display override ----
void Cook::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Cook (House Help)\n"
        << "  Nationality: " << nationality << "\n";
}

// ---- heist.cpp lines 327-332: Guard::display override ----
void Guard::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Guard (House Help)\n"
        << "  Nationality: " << nationality << "\n";
}

// ---- heist.cpp lines 341-346: Servant::display override ----
void Servant::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Servant (House Help)\n"
        << "  Nationality: " << nationality << "\n";
}

// ---- heist.cpp lines 354-361: OwnerChild::display override ----
void OwnerChild::display() const
{
    cout << "  Name       : " << characterName << "\n"
        << "  Role       : Owner's teenage child (Close Relation)\n"
        << "  Nationality: " << nationality << "\n"
        << "  Note       : Aged 15-19 and panicked.\n";
}
int OwnerChild::requiredCredibility() const { return 75; }

// ---- heist.cpp lines 372-377: Detective::display override ----
void Detective::display() const
{
    cout << "  Detective  : " << characterName << "\n"
        << "  Credibility: " << credibility << "\n"
        << "  Turns used : " << turns << "\n";
}

// ---- heist.cpp lines 1100-1103: Polymorphic call person->display() in interviewPerson() ----
    Clue clue = person->getClue();
    cout << "\n";
    person->display();
    cout << "\n";

