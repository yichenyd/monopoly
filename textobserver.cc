export module textobserver;
import gamecontroller;
import observer;
import <memory>;
import <string>;
using namespace std;

// TextObserver is a subclass of Observer
export class TextObserver : public Observer {
    GameController* subject;

    void renderBoard();
    string getImprovementLine(int index); // return a string of 7 characters, to show on board how many improvements exist and by which owner
    string getPlayersOnSquare(int index); // shows a player symbol on the board on the square they are on

 public:
    explicit TextObserver(GameController* s);
    ~TextObserver();
    
    void notify() override; // called to notify all observers
};
