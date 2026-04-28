export module gamecontroller;
import <vector>;
import <string>;
import <memory>;
import <iostream>;
import player;
import dice;
import board;
import square;
import subject;
import ownable;
import academicbuilding;
import residence;
import gym;
using namespace std;

export class GameController : public Subject {
    Player** players;
    shared_ptr<Board> board;
    Dice dice;
    int currentPlayer;
    int playerCount;

    void executeAssetTransfer(Player* payPlayer, Player* receivePlayer);
    void returnPropertiesToBank(Player* player);
    void afterLanding(Player* player, int rollSum);

 public:
    GameController();
    ~GameController();
    void initGame(int numPlayers, const vector<char>& playerNames = {}); 
    void rollDice();
    void rollDice(int die1, int die2);
    void nextTurn(); 
    bool trade(string target, string give, string receive); 
    bool improveProperty(string propertyName, bool buy);
    bool mortgageProperty(string propertyName); 
    bool unmortgageProperty(string propertyName); 
    void declareBankruptcy();
    void startAuction(Ownable* property);
    bool checkWin();
    void getState();
    shared_ptr<Board> getBoard() const;
    Player* getPlayer(int index) const;
    int getCurrentPlayerIndex() const;
    bool saveGame(const string& filename) const;
    bool loadGame(const string& filename);
    void handleLanding(Player* p, int lastRoll);
};
