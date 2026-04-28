export module player;
import <string>;
using namespace std;

export class Player {
    string name;
    char piece;
    int money;
    int position;
    int timsCup;
    int turnInTimsLine;
    int doubleRoll;
    bool isBankrupt;
    int propertyCount = 0;
    int propertyValue = 0;
    int residenceCount = 0;
    int gymCount = 0;

 public:
    Player(string name, char piece);
    string getName() const; // gets the name of the player
    char getPiece() const;  // gets the piece
    int getMoney() const;   // gets money
    int getPosition() const;    // gets index

    int getTimsCups() const;    // gets tims cup count
    int getTurnsInTimsLine() const; // gets tims line turn count
    int getDoubleRolls() const;  // gets the double roll count

    int getPropertyCount() const; // gets the property count
    bool getIsBankrupt() const; // gets if the player is bankrupt
    int getNetWorth() const;    // gets net worth
    int getResidenceCount() const;  // gets residence count
    int getGymCount() const;    // gets gym count
    void modifyMoney(int amount);   // modifies money
    void modifyPropertyValue(int amount);  // modifies property value
    void move(int distance);    // moves the player by the distance passed by value
    void moveTo(int squareIndex);   // moves the player to the passed index

    void increaseDoubleRolls(); 
    void resetDoubleRoll(); // resets the double roll count to zero
    void resetDoubleRolls(); // calls resetDoubleRoll
    void increaseTimsLineTurn(); // increases the turn in tims line
    void resetTimsLineTurn();

    void setMoney(int amount);  // sets money
    void setPosition(int squareIndex);  // sets index

    void setTimsCups(int count); // sets tims cup count to the passed value
    void setTurnsInTimsLine(int turns); // sets tims turn to the passed value
    void setDoubleRolls(int rolls); // sets the double roll count to the passed value

    void setBankrupt(bool status); // sets bankrupt status
    void clearProperties();
    void addProperty(int cost, bool isResidence, bool isGym); // adds property
    void removeProperty(int cost, bool isResidence, bool isGym);  // removes property
    void addRimCup();   // adds rim cup count
    bool useRimCup();   // uses rim cup
};
