// Module 5: Clue System
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 191-201: struct Clue (carrier from Location/Character to Scrabble) ----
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

// ---- heist.h lines 228-250: Class TileRack ----
class TileRack
{
private:
    DynamicArray<Clue> tiles;
    int maxTiles;
public:
    TileRack(int maxTilesAllowed = 8);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    void addTile(const Clue& clue);
    Clue removeLastTile();
    int getCount() const;
    int getCapacity() const;
    bool isFull() const;
    bool isEmpty() const;
    void clear();
    void display() const;
    string toSlotString() const;

    string operator+(const TileRack& other) const;
};

