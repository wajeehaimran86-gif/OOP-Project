// Module 9: Abstract Character and Polymorphism
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 254-276: Abstract Character (pure virtual display()) ----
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

