// Module 1: Setup 3-file Structure, Struct & Enum
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 1-10: Include guard, headers, enums GameState / MenuChoice / WordRow ----
#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <string>
using namespace std;

enum class GameState { Menu, Playing, Won, Lost, Exit };
enum class MenuChoice { NewGame = 1, ScoreBoard, About, Rules, Exit };
enum class WordRow { Word1 = 1, Word2 = 2 };

// ---- heist.h lines 12-18: Shared helper declarations used by every module ----
string toUpperCase(const string& text);
string trimText(const string& text);
int splitLine(const string& line, char separator, string parts[], int maxParts);
bool parseInt(const string& text, int& value);
string prettyName(const string& text);
string todayDate();
string toText(int number);

// ---- heist.h lines 177-226: Structs Tile, Clue, Location, ClueProfile ----
struct Tile
{
    char tileLetter;
    bool filled;

    Tile() : tileLetter('_'), filled(false) {}
    Tile(char letter, bool isFilled) : tileLetter(letter), filled(isFilled) {}

    bool operator==(const Tile& other) const { return tileLetter == other.tileLetter; }

    friend ostream& operator<<(ostream& os, const Tile& tile);
    friend istream& operator>>(istream& is, Tile& tile);
};

struct Clue
{
    char clueLetter;
    int cluePosition;
    WordRow clueRow;

    Clue() : clueLetter('?'), cluePosition(0), clueRow(WordRow::Word1) {}
    Clue(char letter, int position, WordRow row)
        : clueLetter(letter), cluePosition(position), clueRow(row) {
    }
};

struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;

    static int letterColumn;

    Location() : locName(""), letterClueLoc('?'), boardPosLoc(0),
        locRow(WordRow::Word1), locSearchFlag(false) {
    }

    friend ostream& operator<<(ostream& os, const Location& loc);
    friend istream& operator>>(istream& is, Location& loc);
};

struct ClueProfile
{
    string role;
    string word1;
    string word2;
};

