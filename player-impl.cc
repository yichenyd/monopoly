module player;
using namespace std;

Player::Player(string name, char piece) : name{name}, piece{piece}, money{1500}, position{0}, timsCup{0},
      turnInTimsLine{0}, doubleRoll{0}, isBankrupt{false}, propertyCount{0}, propertyValue{0},
      residenceCount{0}, gymCount{0} {}

string Player::getName() const { return name; }

char Player::getPiece() const { return piece; } // getter

int Player::getMoney() const { return money; }  // getter

int Player::getPosition() const { return position; }  // getter

int Player::getTimsCups() const { return timsCup; }  // getter

int Player::getTurnsInTimsLine() const { return turnInTimsLine; }  // getter

int Player::getDoubleRolls() const { return doubleRoll; }  // getter

int Player::getPropertyCount() const { return propertyCount; }  // getter

bool Player::getIsBankrupt() const { return isBankrupt; }   // getter

int Player::getResidenceCount() const { return residenceCount; }   // getter

int Player::getGymCount() const { return gymCount; }  // getter

int Player::getNetWorth() const { return money + propertyValue; } // getter

void Player::modifyMoney(int amount) { money += amount; }  // setter

void Player::modifyPropertyValue(int amount) { propertyValue += amount; }   // setter

void Player::move(int distance) {
    int newMove = position + distance;
    int squareCount = 40;
    if (newMove >= squareCount && distance > 0) {  // if player moves past the starting point, player collects $200
        position = newMove % squareCount;
        int osapMoney = 200;
        modifyMoney(osapMoney);
    } else if (newMove < 0) {
        position = (newMove % squareCount) + squareCount;
    } else {
        position = newMove;
    }
}

void Player::moveTo(int squareIndex) { // move to the given index
    position = squareIndex; 
}

void Player::increaseDoubleRolls() { // increase the number of double rolls
    ++doubleRoll; 
}

void Player::resetDoubleRoll() { // reset double roll to 0
    doubleRoll = 0; 
}

void Player::resetDoubleRolls() { // reset double roll
    resetDoubleRoll(); 
}

void Player::increaseTimsLineTurn() { // increase the turn in the tims line
    ++turnInTimsLine; 
}

void Player::resetTimsLineTurn() { // reset tims line turn
    turnInTimsLine = 0; 
}

void Player::setBankrupt(bool status) { // set player bankrupt
    isBankrupt = status; 
}

void Player::addProperty(int cost, bool isResidence, bool isGym) { // add property of player
    ++propertyCount;
    propertyValue += cost;
    if (isResidence) {
        ++residenceCount;
    }
    if (isGym) {
        ++gymCount;
    }
}

void Player::removeProperty(int cost, bool isResidence, bool isGym) { // remove the property
    --propertyCount;
    propertyValue -= cost;
    if (isResidence) {
        --residenceCount;
    }
    if (isGym) {
        --gymCount;
    }
}

void Player::addRimCup() { // add the rim cup
    ++timsCup; 
}

bool Player::useRimCup() { // use rim cup
    if (timsCup > 0) { 
        --timsCup; 
        return true; 
    }
    return false;
}

void Player::setMoney(int amount) { // set money to the given amount
    money = amount; 
}

void Player::setPosition(int squareIndex) { // set position to the index
    position = squareIndex; 
}

void Player::setTimsCups(int count) { // set tim cups to the given count
    timsCup = count; 
}

void Player::setTurnsInTimsLine(int turns) { // set the turn in line to given turns
    turnInTimsLine = turns; 
}

void Player::setDoubleRolls(int rolls) { // set double rolls to given rolls
    doubleRoll = rolls; 
}

void Player::clearProperties() { // clear the properties
    propertyCount = 0;
    propertyValue = 0;
    residenceCount = 0;
    gymCount = 0;
}
