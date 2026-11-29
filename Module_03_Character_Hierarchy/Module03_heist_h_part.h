// Module 3: Character Hierarchy
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 252-388: Character, Victim, Suspect, BusinessRelations, CloseRelations, HouseHelp, Partner, PA (diamond), Cook, Guard, Servant, OwnerChild, Detective ----
class GameEngine;

class Character
{
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewed;
public:
    Character(const string& name, const string& role, const string& nation);
    virtual ~Character();

    virtual void display() const = 0;
    virtual Clue getClue() const;
    virtual int requiredCredibility() const;

    string getName() const;
    string getRole() const;
    string getNationality() const;

    friend class GameEngine;
    friend ostream& operator<<(ostream& os, const Character& c);
};

class Victim : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;
public:
    Victim(const string& name, const string& nation, const Clue& clue);
    void display() const override;
    Clue getClue() const override;
    int requiredCredibility() const override;
};

class Suspect : public Character
{
protected:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;
public:
    Suspect(const string& name, const string& role, const string& nation, const Clue& clue);
    Clue getClue() const override;
};

class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations(const string& name, const string& role, const string& nation, const Clue& clue);
};

class CloseRelations : virtual public Suspect
{
public:
    CloseRelations(const string& name, const string& role, const string& nation, const Clue& clue);
};

class HouseHelp : public Suspect
{
public:
    HouseHelp(const string& name, const string& role, const string& nation, const Clue& clue);
};

class Partner : public BusinessRelations
{
public:
    Partner(const string& name, const string& role, const string& nation, const Clue& clue);
    void display() const override;
    int requiredCredibility() const override;
};

class PA : public BusinessRelations, public CloseRelations
{
public:
    PA(const string& name, const string& nation, const Clue& clue);
    void display() const override;
    int requiredCredibility() const override;
};

class Cook : public HouseHelp
{
public:
    Cook(const string& name, const string& nation, const Clue& clue);
    void display() const override;
};

class Guard : public HouseHelp
{
public:
    Guard(const string& name, const string& nation, const Clue& clue);
    void display() const override;
};

class Servant : public HouseHelp
{
public:
    Servant(const string& name, const string& nation, const Clue& clue);
    void display() const override;
};

class OwnerChild : public CloseRelations
{
public:
    OwnerChild(const string& name, const string& nation, const Clue& clue);
    void display() const override;
    int requiredCredibility() const override;
};

class Detective : public Character
{
private:
    int credibility;
    int turns;
    TileRack rackWord1;
    TileRack rackWord2;
    string solvedWord1;
    string solvedWord2;
public:
    Detective(const string& name = "Detective", int startCredibility = 100);
    void display() const override;

    void resetFor(const string& name, int startCredibility);
    int getCredibility() const;
    int getTurns() const;
    void loseCredibility(int amount);
    void useTurn();
    TileRack& getRack(WordRow row);
    void setSolvedWord(WordRow row, const string& word);
    bool hasSolved(WordRow row) const;
    bool hasSolvedBoth() const;
    string getSolvedWord(WordRow row) const;
};

