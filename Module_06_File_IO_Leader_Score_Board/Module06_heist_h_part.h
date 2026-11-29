// Module 6: File I/O, and Leader/Score Board
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 441-471: Classes GameRules and ScoreBoard ----
class GameRules
{
private:
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    string winCondition;
    string loseCondition;
    bool loadedFromFile;
    void useDefaults();
public:
    GameRules();
    void load(const string& fileName);
    void display() const;
    int getMaxTurns() const;
    int getStartingCredibility() const;
    int getWrongTurnPenalty() const;
    int getWrongWordPenalty() const;
};

class ScoreBoard
{
private:
    string fileName;
public:
    ScoreBoard(const string& file);
    void addScore(const string& detective, const string& result, int credibility,
        int turnsLeft, const string& culprit, const string& date);
    void display() const;
};

