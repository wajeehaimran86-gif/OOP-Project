// Module 12: Singleton Game Engine
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 473-528: Class GameEngine (private ctor, deleted copy, getInstance) ----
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

    GameEngine();
    GameEngine(const GameEngine&);
    GameEngine& operator=(const GameEngine&);

    void clearScreen() const;
    void pauseForEnter() const;
    string readLine();
    int readChoice(int low, int high, const string& prompt = "Choice: ");
    bool askYesNo(const string& question);
    void showTitle() const;
    void showMainMenu();
    void showAbout() const;
    void showStatus() const;

    void startNewGame();
    void chooseDetectiveName();
    void loadClueFile();
    void loadLocationFile();
    void loadCharacterFile();
    void releaseCharacters();

    void playTurn();
    void visitLocation();
    void interviewPerson();
    void viewBoard();
    void formWord();
    void revealCulprit();
    void accuseSuspect();
    void quitGame();
    void checkEndConditions();
    void finishGame();
public:
    static GameEngine& getInstance();
    ~GameEngine();

    void setScoreBoard(ScoreBoard* board);
    void run();
    void handleException(const GameException& error);
};

