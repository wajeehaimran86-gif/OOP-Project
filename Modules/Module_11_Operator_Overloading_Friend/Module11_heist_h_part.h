// Module 11: Operator Overloading and Concept of Friend
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 185-188: Tile::operator== and friend << / >> ----
    bool operator==(const Tile& other) const { return tileLetter == other.tileLetter; }

    friend ostream& operator<<(ostream& os, const Tile& tile);
    friend istream& operator>>(istream& is, Tile& tile);

// ---- heist.h lines 217-218: Location friend << / >> ----
    friend ostream& operator<<(ostream& os, const Location& loc);
    friend istream& operator>>(istream& is, Location& loc);

// ---- heist.h lines 249-249: TileRack::operator+ ----
    string operator+(const TileRack& other) const;

// ---- heist.h lines 274-275: friend class GameEngine + friend << for Character ----
    friend class GameEngine;
    friend ostream& operator<<(ostream& os, const Character& c);

// ---- heist.h lines 438-438: Scrabble friend << ----
    friend ostream& operator<<(ostream& os, const Scrabble& board);

