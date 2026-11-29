// Module 10: Class Relationships
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 390-396: AGGREGATION/containment: Cottage holds its Location array ----
class Cottage
{
private:

    DynamicArray<Location> locations;
public:
    static const int LOCATION_COUNT = 7;

// ---- heist.h lines 473-488: COMPOSITION (Detective, Cottage, Scrabble, TileRack in GameEngine) + ASSOCIATION (ScoreBoard*) ----
class GameEngine
{
private:
    GameState state;
    GameRules rules;
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack evidenceRack;
    ScoreBoard* scoreBoard;

    DynamicArray<Character*> people;
    DynamicArray<ClueProfile> profiles;
    int culpritProfile;
    bool culpritRevealed;
    bool titleShown;

// ---- heist.h lines 274-275: FRIEND: GameEngine is a friend class of Character ----
    friend class GameEngine;
    friend ostream& operator<<(ostream& os, const Character& c);

