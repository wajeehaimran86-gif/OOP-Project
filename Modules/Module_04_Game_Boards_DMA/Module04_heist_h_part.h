// Module 4: Game Boards (DMA)
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 390-439: Classes Cottage and Scrabble ----
class Cottage
{
private:

    DynamicArray<Location> locations;
public:
    static const int LOCATION_COUNT = 7;

    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    void addLocation(const Location& loc);
    int getLocationCount() const;
    bool isSearched(int index) const;
    void markSearched(int index);
    Clue getClueAt(int index) const;
    string getNameAt(int index) const;
    void displayMenu() const;
};

class Scrabble
{
private:
    DynamicArray<Tile> row1;
    DynamicArray<Tile> row2;
    string target1;
    string target2;

    DynamicArray<Tile>& rowFor(WordRow row);
    const DynamicArray<Tile>& rowFor(WordRow row) const;
public:
    static const int WORD1_LENGTH = 7;
    static const int WORD2_LENGTH = 8;

    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void setTargetWords(const string& w1, const string& w2);
    void placeLetter(const Clue& clue);
    bool isRowComplete(WordRow row) const;
    string getRowText(WordRow row) const;
    bool checkWord(WordRow row, const string& guess) const;
    void display() const;

    friend ostream& operator<<(ostream& os, const Scrabble& board);
};

