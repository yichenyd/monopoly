module gamecontroller;
import <iostream>;
import <algorithm>;
import <string>;
import <utility>;
import <fstream>;
import <sstream>;
import academicbuilding;
using namespace std;

GameController::GameController() : players{nullptr}, currentPlayer{0}, playerCount{0} {
    board = make_shared<Board>();
}

GameController::~GameController() {
    if (players != nullptr) {
        for (int i = 0; i < playerCount; ++i) {
            delete players[i];
        }
        delete[] players;
    }
}

void GameController::initGame(int numPlayers, const vector<char>& playerNames) { // start game
    if (players != nullptr) {
        for (int i = 0; i < playerCount; ++i) {
            delete players[i];
        }
        delete[] players;
        players = nullptr;
    }
    playerCount = numPlayers;
    players = new Player*[numPlayers];
    for (int i = 0; i < numPlayers; ++i) {
        string name = "Player" + to_string(i + 1);
        char sign = playerNames[i]; 
        players[i] = new Player(name, sign);
    }
    notifyObservers();
}

void GameController::rollDice() { // roll dice
    Player* player = players[currentPlayer];
    pair<int, int> result = dice.roll();
    int rollSum = result.first + result.second;
    cout << "Dice 1: " << result.first << "    Dice 2: " << result.second << endl;
    if (player->getPosition() == 10 && player->getTurnsInTimsLine() > 0) { 
        if (result.first == result.second) { 
            cout << "Doubles! You are free from Tims Line." << endl;
            player->resetTimsLineTurn();
            player->resetDoubleRoll();
            player->move(rollSum);
            handleLanding(player, rollSum);
        } else {
            player->increaseTimsLineTurn();
            if (player->getTurnsInTimsLine() > 3) {
                cout << "3 turns finished. Paid $50 to leave Tims Line." << endl;
                player->modifyMoney(-50);
                player->resetTimsLineTurn();
                player->move(rollSum);
                handleLanding(player, rollSum);
            } else {
                cout << "Still stuck in Tims Line..." << endl;
            }
        }
        notifyObservers();
        return;
    }
    if (result.first == result.second) {
        player->increaseDoubleRolls(); 
        if (player->getDoubleRolls() == 3) {
            player->moveTo(10);
            player->resetDoubleRoll();
            player->increaseTimsLineTurn(); 
            cout << player->getName() << " rolled 3 doubles! Sent to DC Tims Line." << endl;
            notifyObservers();
            return;
        }
    } else {
        player->resetDoubleRoll();
    }
    player->move(rollSum);
    handleLanding(player, rollSum); 
    afterLanding(player, rollSum);
    notifyObservers();
}

void GameController::rollDice(int die1, int die2) { // roll dice
    Player* p = players[currentPlayer];
    int sum = die1 + die2;
    p->move(sum);
    handleLanding(p, sum); 
    afterLanding(p, sum);
    notifyObservers();
}

// Calls landAt for current position, check if the position has been changed after the 1st landAt, 
// then do landAt for new position by calling itself again
void GameController::handleLanding(Player* p, int lastRoll) {
    int pos = p->getPosition();
    Square* currentSquare = board->getSquare(pos).get(); 
    int oldPos = pos;
    currentSquare->landAt(*p, lastRoll);
    if (p->getPosition() != oldPos) {
        cout << p->getName() << " was moved to " << board->getSquare(p->getPosition())->getName() << "!" << endl;
        handleLanding(p, lastRoll);
    }
}

void GameController::nextTurn() { // new turn for the next player
    Player* player = players[currentPlayer];
    if (player->getDoubleRolls() > 0 && player->getDoubleRolls() < 3) {
        cout << player->getName() << " rolled doubles and gets another turn." << endl;
        return; 
    }
    ++currentPlayer;
    if (currentPlayer >= playerCount) {
        currentPlayer = currentPlayer % playerCount;
    }
    while (players[currentPlayer]->getIsBankrupt()) {
        ++currentPlayer;
        if (currentPlayer >= playerCount) {
            currentPlayer = currentPlayer % playerCount;
        }
    }
    notifyObservers();
}

bool GameController::trade(string target, string give, string receive) { // trade between two players, target format should be PlayerX
    Player* player1 = players[currentPlayer];
    Player* player2 = nullptr;

    for (int i = 0; i < playerCount; ++i) {
        if (players[i]->getName() == target && !players[i]->getIsBankrupt()) {
            player2 = players[i];
            break;
        }
    }
    if (!player2) { // if player2 does not exist return message
        cout << "Invalid target" << endl;
        return false;
    }

    bool isGiveMoney = !give.empty() && isdigit(give[0]);   // check if give is dollars
    bool isReceiveMoney = !receive.empty() && isdigit(receive[0]); // check if receive is dollars
    int giveMoney;
    int receiveMoney;
    Ownable* giveProperty = nullptr;
    Ownable* receiveProperty = nullptr;

    // check conditions for trade
    if (isGiveMoney && isReceiveMoney) {    // trade money with money is not allowed
        cout << "Cannot trade money with money. Invalid input." << endl;
        return false;
    }
    if (isGiveMoney) { // receive has to be a property
        stringstream ss(give);
        ss >> giveMoney;
        if (player1->getMoney() < giveMoney) { // if not enough money to give, fail
            cout << player1->getName() << " doesn't have enough money to trade." << endl;
            return false;
        }
    } else { // give is property, receive has to be money, enough money to give
        int i = 0;
        while(i < 40) {
            Ownable* property = dynamic_cast<Ownable*>(board->getSquare(i).get());
            if (property && property->getName() == give && property->getOwner() == player1) {
                giveProperty = property;
                break;
            }
            ++i;
        }
        if (giveProperty == nullptr) {  // doesn't own the give property, display message
            cout << player1->getName() << " doesn't own " << give << ". Cannot trade." << endl;
            return false;
        }
    }
    if (isReceiveMoney) {   // give has to be property
        stringstream ss(receive);
        ss >> receiveMoney;
        if (player2->getMoney() < receiveMoney) {   // if not enough money to give, fail
            cout << player2->getName() << " doesn't have enough money to trade." << endl;
            return false;
        }
    } else { // receive is property, give has to be money
        int i = 0;
        while (i < 40) { // enough money
            Ownable* property = dynamic_cast<Ownable*>(board->getSquare(i).get());
            if (property && property->getName() == receive && property->getOwner() == player2) {
                receiveProperty = property;
                break;
            }
            ++i;
        }
        if (receiveProperty == nullptr) {   // player2 doesn't own the receive property, display message
            cout << player2->getName() << " doesn't own " << receive << ". Cannot trade." << endl;
            return false;
        }
    }


    // now execute the real trade
    // when give and receive are both properties, still excecutes.
    if (!giveProperty) {    // receive is property, give is money
        player1->modifyMoney(-giveMoney);
        player2->modifyMoney(giveMoney);
    } 
    if (giveProperty) {   // receive is money, give is property
        bool isRes = dynamic_cast<Residence*>(giveProperty) != nullptr;
        bool isGym = dynamic_cast<Gym*>(giveProperty) != nullptr;

        player1->removeProperty(giveProperty->getCost(), isRes, isGym);
        player2->addProperty(giveProperty->getCost(), isRes, isGym);

        giveProperty->setOwner(player2);
    }
    if (!receiveProperty) { // receive is money, give is property
        player2->modifyMoney(-receiveMoney);
        player1->modifyMoney(receiveMoney);
    } 
    if (receiveProperty) {    // receive is property, give is money
        bool isRes = dynamic_cast<Residence*>(receiveProperty) != nullptr;
        bool isGym = dynamic_cast<Gym*>(receiveProperty) != nullptr;

        player2->removeProperty(receiveProperty->getCost(), isRes, isGym);
        player1->addProperty(receiveProperty->getCost(), isRes, isGym);

        receiveProperty->setOwner(player1);
    }
    
    cout << player1->getName() << " gave " << player2->getName() << " " << give << " and received $" << receive << endl;
    notifyObservers();
    return true;
}

bool GameController::improveProperty(string propertyName, bool buy) { // improve a property
    const int squareCount = 40;
    bool isValidProperty = false;
    Player* player = players[currentPlayer];
    int i = 0;
    while(i < squareCount) {
        shared_ptr<Square> square = board->getSquare(i);
        string buildName = square->getName();
        if (buildName == propertyName) {
            isValidProperty = true;
            AcademicBuilding* acaBuilding = dynamic_cast<AcademicBuilding*>(square.get());
            if (acaBuilding != nullptr) {
                if (acaBuilding->getOwner() != player) { // check if the player is the owner
                    cout << player->getName() << " doesn't own " << propertyName << endl;
                    return false;
                }
                if (buy == true) {
                    // check if player owns the whole monopoly block before allowing improvements
                    string block = acaBuilding->getBlock();
                    bool ownsBlock = true;
                    int j = 0;
                    while (j < squareCount) {
                        shared_ptr<Square> sq = board->getSquare(j);
                        if (sq->isAcademic()) {   // check if building is academic
                            AcademicBuilding* ab = dynamic_cast<AcademicBuilding*>(sq.get());
                            if (ab->getBlock() == block && ab->getOwner() != player) {
                                ownsBlock = false;
                                break;
                            }
                        }
                        ++j;
                    }
                    if (ownsBlock == false) {   // if player does not own the whole block output message and return false
                        cout << player->getName() << " doesn't own the whole monopoly block: " << block << "." << endl;
                        cout << "Cannot buy improvements." << endl;
                        return false;
                    }
                    acaBuilding->addImprovements();
                }
            }
        }
        ++i;
    }
    notifyObservers();
    return isValidProperty;
}

bool GameController::mortgageProperty(string propertyName) { // mortage a property
    const int buildingCount = 40;
    bool isValidProperty = false;
    Player* player = players[currentPlayer];
    int i = 0;
    while(i < buildingCount) {
        shared_ptr<Square> square = board->getSquare(i);
        string buildName = square->getName();
        if (buildName == propertyName) {
            isValidProperty = true;
            Ownable* property = dynamic_cast<Ownable*>(square.get());
            if (property != nullptr) {
                if (property->getOwner() != player) { // check if the player is the owner
                    cout << player->getName() << " doesn't own " << propertyName << endl;
                    return false;
                }
                AcademicBuilding* acaBuilding = dynamic_cast<AcademicBuilding*>(property); // if AcademicBuilding check for improvements
                if (acaBuilding == nullptr || acaBuilding->getImprovements() == 0) {
                    property->mortgage();
                    cout << "Mortgage is successfully executed." << endl;
                } else{
                    cout << "Improvements exist. Sell improvements before mortgaging." << endl;
                }
            }
        }
        ++i;
    }
    notifyObservers();
    return isValidProperty;
}

bool GameController::unmortgageProperty(string propertyName) { // unmortage a property
    const int buildingCount = 40;
    bool isValidProperty = false;
    Player* player = players[currentPlayer];
    int i = 0;
    while (i < buildingCount) {
        shared_ptr<Square> square = board->getSquare(i);
        string buildName = square->getName();
        if (buildName == propertyName) {
            isValidProperty = true;
            Ownable* property = dynamic_cast<Ownable*>(square.get());
            if (property != nullptr) {
                if (property->getOwner() != player) { // check if the player is the owner
                    cout << player->getName() << " doesn't own " << propertyName << endl;
                    return false;
                }
                AcademicBuilding* acaBuilding = dynamic_cast<AcademicBuilding*>(property); // if AcademicBuilding check for improvements
                if (acaBuilding == nullptr || acaBuilding->getImprovements() == 0) {
                    property->unmortgage();
                    cout << "Unmortgage is successfully executed." << endl;
                } else {
                    cout << "Unmortgage failed to execute. You do not own the property." << endl;
                }
            }
        }
        ++i;
    }
    notifyObservers();
    return isValidProperty;
}

void GameController::declareBankruptcy() { //declare bankruptcy for the player
    Player* player = players[currentPlayer];
    returnPropertiesToBank(player);
    player->setBankrupt(true);
    cout << player->getName() << " declared bankruptcy" << endl;
    checkWin();
    nextTurn();
    notifyObservers();
}

bool GameController::checkWin() { // check if player wins the game
    int curPlayerCount = 0;
    Player* winner = nullptr;
    int i = 0;
    while (i < playerCount) {
        if (!players[i]->getIsBankrupt()) {
            ++curPlayerCount;
            if (curPlayerCount > 1) break;
            winner = players[i];
        }
        ++i;
    }
    if (curPlayerCount == 1 && winner != nullptr) {
        cout << winner->getName() << " wins Watopoly!" << endl;
        return true;
    }
    return false;
}

void GameController::getState() { // output player's state in game
    int i = 0;
    while (i < playerCount) {
        if (!players[i]->getIsBankrupt()) {
            cout << players[i]->getName() << " has $" << players[i]->getMoney() << endl;
            cout << players[i]->getName() << " has properties:";
            // loop through board to find owned properties
            int j = 0;
            while (j < 40) {
                Ownable* prop = dynamic_cast<Ownable*>(board->getSquare(j).get());
                if (prop != nullptr && prop->getOwner() == players[i]) {
                    cout << " " << prop->getName();
                }
                ++j;
            }
            cout << endl;
        }
        ++i;
    }
}

void GameController::startAuction(Ownable* property) { // auction for the property
    bool* auction = new bool[playerCount];
    int poolCount = 0;
    int highPrice = 0;
    Player* winner = nullptr;
    int curPlayer = currentPlayer;
    int i = 0;
    while (i < playerCount) {
        if (!players[i]->getIsBankrupt()) {
            auction[i] = true;
            ++poolCount;
        } else {
            auction[i] = false;
        }
        ++i;
    }
    cout << "Auction Starts!" << endl;
    cout << "Please enter a price greater than current bid or else withdraw from the auction" << endl;
    while (poolCount > 1) {
        if (auction[curPlayer]) {
            int curPrice = 0;
            cout << "Current bid: $" << highPrice <<endl;
            cout << "Input the price: $";
            if (cin >> curPrice) {
                if (curPrice > highPrice) { // update the bid
                    highPrice = curPrice;
                    winner = players[curPlayer];
                } else { // less than bid, so withdraw from auction
                    auction[curPlayer] = false;
                    --poolCount;
                }
            } else {
                auction[curPlayer] = false;
                --poolCount;
            }
        }
        ++curPlayer;
        curPlayer %= playerCount;
    }
    if (winner != nullptr) {
        winner->modifyMoney(-highPrice);
        winner->addProperty(property->getCost(), dynamic_cast<Residence*>(property) != nullptr, dynamic_cast<Gym*>(property) != nullptr);
        property->setOwner(winner);
    }
    delete[] auction;
    notifyObservers();
}

void GameController::executeAssetTransfer(Player* payPlayer, Player* receivePlayer) { // transfer assets
    int transferMoney = payPlayer->getMoney();
    payPlayer->modifyMoney(-transferMoney);
    receivePlayer->modifyMoney(transferMoney);
    int squareCount = 40;
    int i = 0;
    while (i < squareCount) {
        Ownable* property = dynamic_cast<Ownable*>(board->getSquare(i).get());
        if (property != nullptr && property->getOwner() == payPlayer) {
            bool isRes = dynamic_cast<Residence*>(property) != nullptr;
            bool isGym = dynamic_cast<Gym*>(property) != nullptr;
            payPlayer->removeProperty(property->getCost(), isRes, isGym);
            receivePlayer->addProperty(property->getCost(), isRes, isGym);
            property->setOwner(receivePlayer);
        }
        ++i;
    }
}

void GameController::returnPropertiesToBank(Player* player) { // return the player's property to bank
    int i = 0;
    while (i < 40) {
        Ownable* property = dynamic_cast<Ownable*>(board->getSquare(i).get());
        if (property != nullptr && property->getOwner() == player) {
            bool isRes = dynamic_cast<Residence*>(property) != nullptr;
            bool isGym = dynamic_cast<Gym*>(property) != nullptr;
            player->removeProperty(property->getCost(), isRes, isGym);
            if (property->isMortgaged()) property->setMortgaged(false);
            property->setOwner(nullptr);
        }
        ++i;
    }
}

shared_ptr<Board> GameController::getBoard() const { // return the board
    return board; 
}

Player* GameController::getPlayer(int index) const { // return the player
    if (index >= 0 && index < playerCount) return players[index];
    return nullptr;
}

int GameController::getCurrentPlayerIndex() const { // return the index of current player
    return currentPlayer; 
}

bool GameController::saveGame(const string& filename) const { // save current game
    ofstream out{filename};
    if (!out) {
        return false;
    }
    out << "WATOPOLY_SAVE_V1\n";
    out << playerCount << ' ' << currentPlayer << '\n';
    int i = 0;
    while (i < playerCount) {
        Player* player = players[i];
        out << player->getName() << ' '
            << player->getPiece() << ' '
            << player->getMoney() << ' '
            << player->getPosition() << ' '
            << player->getTimsCups() << ' '
            << player->getTurnsInTimsLine() << ' '
            << player->getDoubleRolls() << ' '
            << player->getIsBankrupt() << '\n';
        ++i;
    }
    int j = 0;
    while (j < 40) {
        auto square = board->getSquare(j);
        Ownable* property = dynamic_cast<Ownable*>(square.get());
        int ownerIndex = -1;
        int mortgaged = 0;
        int improvements = 0;
        if (property != nullptr) {
            Player* owner = static_cast<Player*>(property->getOwner());
            int k = 0;
            while (k < playerCount) {
                if (players[k] == owner) {
                    ownerIndex = k;
                    break;
                }
                ++k;
            }
            mortgaged = property->isMortgaged();
            improvements = property->getImprovements();
        }
        out << j << ' ' << ownerIndex << ' ' << mortgaged << ' ' << improvements << '\n';
        ++j;
    }
    return true;
}

bool GameController::loadGame(const string& file) { // load current game
    ifstream in{file};
    if (!in) return false;
    string header;
    if (!(in >> header) || header != "WATOPOLY_SAVE_V1") {
        return false;
    }
    int loadedPlayerCount = 0;
    int loadedCurrentPlayer = 0;
    if (!(in >> loadedPlayerCount >> loadedCurrentPlayer) || loadedPlayerCount < 2 || loadedPlayerCount > 6) return false;
    if (players != nullptr) {
        for (int i = 0; i < playerCount; ++i) {
            delete players[i];
        }
        delete[] players;
        players = nullptr;
    }
    playerCount = loadedPlayerCount;
    currentPlayer = loadedCurrentPlayer;
    players = new Player*[playerCount];
    
    int j = 0;
    while (j < playerCount) {
        string name;
        char piece;
        int money;
        int position;
        int timsCups;
        int turnsInTimsLine;
        int doubleRolls;
        int isBankrupt;

        if (!(in >> name >> piece >> money >> position >> timsCups >> turnsInTimsLine >> doubleRolls >> isBankrupt)) return false;

        players[j] = new Player(name, piece);
        players[j]->setMoney(money);
        players[j]->setPosition(position);
        players[j]->setTimsCups(timsCups);
        players[j]->setTurnsInTimsLine(turnsInTimsLine);
        players[j]->setDoubleRolls(doubleRolls);
        players[j]->setBankrupt(isBankrupt != 0);
        players[j]->clearProperties();

        ++j;
    }

    int squareCount = 40;

    int k = 0;
    while (k < squareCount) {
        auto square = board->getSquare(k);
        Ownable* property = dynamic_cast<Ownable*>(square.get());
        if (property != nullptr) {
            property->setOwner(nullptr);
            property->setMortgaged(false);
            if (auto* academic = dynamic_cast<AcademicBuilding*>(property)) {
                academic->setImprovements(0);
            }
        }
        ++k;
    }

    int line = 0;
    while (line < squareCount) {
        int squareIndex;
        int ownerIndex;
        int mortgaged;
        int improvements;

        if (!(in >> squareIndex >> ownerIndex >> mortgaged >> improvements)) return false;

        auto square = board->getSquare(squareIndex);

        Ownable* property = dynamic_cast<Ownable*>(square.get());
        if (property == nullptr) { ++line; continue; }

        if (ownerIndex >= 0 && ownerIndex < playerCount) {
            property->setOwner(players[ownerIndex]);
            players[ownerIndex]->addProperty(property->getCost(), dynamic_cast<Residence*>(property) != nullptr, dynamic_cast<Gym*>(property) != nullptr);
        } else {
            property->setOwner(nullptr);
        }

        property->setMortgaged(mortgaged != 0);
        if (auto* academic = dynamic_cast<AcademicBuilding*>(property)) {
            academic->setImprovements(improvements);
        }

        ++line;
    }
    
    if (currentPlayer < 0 || currentPlayer >= playerCount) {
        currentPlayer = 0;
    }
    notifyObservers();
    return true;
}

void GameController::afterLanding(Player* player, int rollSum) { // handles after landing at a new place (especially ownable)
    auto sq = board->getSquare(player->getPosition());
    Ownable* property = dynamic_cast<Ownable*>(sq.get());
    if (property != nullptr && !property->isOwned()) {
        cout << "Buy " << property->getName() << " for $" << property->getCost() << "? (y/n): ";
        char response;
        cin >> response;
        if (response == 'y') {
            int price = property->getCost();
            if (player->getMoney() >= price) {
                property->setOwner(player);
                player->addProperty(price, dynamic_cast<Residence*>(property) != nullptr, dynamic_cast<Gym*>(property) != nullptr);
                player->modifyMoney(-price);
                cout << player->getName() << " bought " << property->getName() << " for $" << price << endl;
            } else {
                cout << player->getName() << " does not have enough money to buy " << property->getName() << endl;
                startAuction(property);
            }
        } else {
            cout << player->getName() << " does not want to buy " << property->getName() << endl;
            startAuction(property);
        }
    }
}
