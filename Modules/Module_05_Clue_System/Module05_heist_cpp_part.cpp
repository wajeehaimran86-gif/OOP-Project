// Module 5: Clue System
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 171-230: TileRack implementation (add/remove, full/empty checks, display) ----
TileRack::TileRack(int maxTilesAllowed) : tiles(maxTilesAllowed), maxTiles(maxTilesAllowed) {}

TileRack::TileRack(const TileRack& other) : tiles(other.tiles), maxTiles(other.maxTiles) {}

TileRack& TileRack::operator=(const TileRack& other)
{
    if (this != &other)
    {
        tiles = other.tiles;
        maxTiles = other.maxTiles;
    }
    return *this;
}

TileRack::~TileRack() {}
void TileRack::addTile(const Clue& clue)
{
    if (isFull())
        throw RackFullException("The tile rack is full");
    tiles.add(clue);
}
Clue TileRack::removeLastTile()
{
    if (isEmpty())
        throw RackEmptyException("The tile rack is empty");
    int last = tiles.size() - 1;
    Clue removed = tiles[last];
    DynamicArray<Clue> rebuilt(maxTiles);
    for (int i = 0; i < last; i++)
        rebuilt.add(tiles[i]);
    tiles = rebuilt;
    return removed;
}

int TileRack::getCount() const { return tiles.size(); }
int TileRack::getCapacity() const { return maxTiles; }
bool TileRack::isFull() const { return tiles.size() >= maxTiles; }
bool TileRack::isEmpty() const { return tiles.isEmpty(); }
void TileRack::clear() { tiles.clear(); }
void TileRack::display() const
{
    if (isEmpty())
    {
        cout << "(empty)";
        return;
    }
    for (int i = 0; i < tiles.size(); i++)
        cout << tiles[i].clueLetter << "(" << tiles[i].cluePosition << ") ";
}
string TileRack::toSlotString() const
{
    string slots(maxTiles, '_');
    for (int i = 0; i < tiles.size(); i++)
    {
        int position = tiles[i].cluePosition;
        if (position >= 1 && position <= maxTiles)
            slots[position - 1] = tiles[i].clueLetter;
    }
    return slots;
}

