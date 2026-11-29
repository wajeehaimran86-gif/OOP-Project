// Module 7: Exception Handling
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 20-95: GameException + 12 derived exceptions (messages start with HEIST ERROR) ----
class GameException
{
protected:
    string message;
    bool costsCredibility;
public:
    GameException(const string& text, bool costs)
        : message("HEIST ERROR: " + text), costsCredibility(costs) {
    }
    virtual ~GameException() {}
    const string& what() const { return message; }
    bool penalizesPlayer() const { return costsCredibility; }
    virtual bool abortsGame() const { return false; }
};

class InvalidInputException : public GameException
{
public:
    InvalidInputException(const string& t) : GameException(t, true) {}
};
class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(const string& t) : GameException(t, true) {}
};
class SlotFilledException : public GameException
{
public:
    SlotFilledException(const string& t) : GameException(t, true) {}
};
class InvalidWordException : public GameException
{
public:
    InvalidWordException(const string& t) : GameException(t, true) {}
};
class InterviewDeniedException : public GameException
{
public:
    InterviewDeniedException(const string& t) : GameException(t, true) {}
};
class RowIncompleteException : public GameException
{
public:
    RowIncompleteException(const string& t) : GameException(t, true) {}
};
class EvidenceMissingException : public GameException
{
public:
    EvidenceMissingException(const string& t) : GameException(t, true) {}
};
class WrongAccusationException : public GameException
{
public:
    WrongAccusationException(const string& t) : GameException(t, true) {}
};
class RackFullException : public GameException
{
public:
    RackFullException(const string& t) : GameException(t, false) {}
};
class RackEmptyException : public GameException
{
public:
    RackEmptyException(const string& t) : GameException(t, false) {}
};
class ArrayIndexException : public GameException
{
public:
    ArrayIndexException(const string& t) : GameException(t, false) {}
};
class FileException : public GameException
{
public:
    FileException(const string& t) : GameException(t, false) {}
    bool abortsGame() const { return true; }
};

