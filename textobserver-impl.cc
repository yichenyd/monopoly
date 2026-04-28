module textobserver;

import gamecontroller;
import board;
import square;
import ownable;
import player;
import academicbuilding;
import <iostream>;
import <vector>;
import <string>;
import <iomanip>;

using namespace std;

TextObserver::TextObserver(GameController* s) : subject{s} { // attaches the observer
    subject->attach(this);
}

TextObserver::~TextObserver() { // detaches the observer
    subject->detach(this);
}

// whenever the state changes, board is changed and shown again
void TextObserver::notify() {
    cout << "\n--- Current Map (Player Pieces: ";
    bool first = true;
    for (int i = 0; i < 6; ++i) {
        Player* p = subject->getPlayer(i);
        if (p && !p->getIsBankrupt()) {  // if player exists and is not bankrupt
            if (!first) cout << ", ";
            cout << "P" << (i + 1) << ":" << p->getPiece();
            first = false;
        }
    }
    cout << ") ---" << endl;
    renderBoard();
}

// checks if building name is within 7 spaces
string formatName(string name) {
    if (name.length() > 7) return name.substr(0, 7);
    return name;
}

// generates a string representing how many improvements and the owner
string TextObserver::getImprovementLine(int index) {
    string line = "       ";
    shared_ptr<Square> s = subject->getBoard()->getSquare(index);
    Ownable* property = dynamic_cast<Ownable*>(s.get());
    if (!property) return line;
    int imps = property->getImprovements(); 
    for (int i = 0; i < imps && i < 5; ++i) line[i] = 'I';
    Player* owner = property->getOwner();
    if (owner) {
        line[6] = owner->getPiece();
    }
    return line;
}

// determines if a ------- should be generated only for acedemicbuildings
string getDivider(shared_ptr<Square> s) {
    if (dynamic_cast<AcademicBuilding*>(s.get())) {
        return "-------";
    }
    return "       ";
}

// generates a string of all players on a particular square
string TextObserver::getPlayersOnSquare(int index) {
    string pLine = "";
    for (int i = 0; i < 6; ++i) {
        Player* p = subject->getPlayer(i);
        if (p && !p->getIsBankrupt() && p->getPosition() == index) { // if player exists, not bankrupt, and the index and the position matches
            pLine += p->getPiece();
        }
    }
    if (pLine.length() > 7) pLine = pLine.substr(0, 7);
    return pLine;
}

// prints the board
void TextObserver::renderBoard() {
    auto b = subject->getBoard();

    // top
    cout << string(89, '_') << endl;
    // 1. improvements and owner
    for (int i = 20; i <= 30; ++i) cout << "|" << getImprovementLine(i);
    cout << "|" << endl;
    // 2. divider -------
    for (int i = 20; i <= 30; ++i) cout << "|" << getDivider(b->getSquare(i));
    cout << "|" << endl;
    // 3. square name
    for (int i = 20; i <= 30; ++i) cout << "|" << left << setw(7) << formatName(b->getSquare(i)->getName());
    cout << "|" << endl;
    // 4. players on the square
    for (int i = 20; i <= 30; ++i) cout << "|" << left << setw(7) << getPlayersOnSquare(i);
    cout << "|" << endl;
    for (int i = 20; i <= 30; ++i) cout << "|_______";
    cout << "|" << endl;

    // middle
    for (int i = 0; i < 9; ++i) {
        int leftIdx = 19 - i;
        int rightIdx = 31 + i;

        // 1. improvements and owner
        cout << "|" << getImprovementLine(leftIdx) << "|" << string(71, ' ') << "|" << getImprovementLine(rightIdx) << "|" << endl;
        // 2. divider -------
        cout << "|" << getDivider(b->getSquare(leftIdx)) << "|" << string(71, ' ') << "|" << getDivider(b->getSquare(rightIdx)) << "|" << endl;
        // 3. square name
        cout << "|" << left << setw(7) << formatName(b->getSquare(leftIdx)->getName()) << "|";
        if (i == 4) cout << string(24, ' ') << "W  A  T  O  P  O  L  Y!" << string(24, ' '); 
        else cout << string(71, ' ');
        cout << "|" << left << setw(7) << formatName(b->getSquare(rightIdx)->getName()) << "|" << endl;
        // 4. players on the square
        cout << "|" << left << setw(7) << getPlayersOnSquare(leftIdx) << "|";
        cout << string(71, ' ');
        cout << "|" << left << setw(7) << getPlayersOnSquare(rightIdx) << "|" << endl;

        if (i < 8) cout << "|_______|" << string(71, ' ') << "|_______|" << endl;
    }

    // bottom line
    cout << "|_______|_______________________________________________________________________|_______|" << endl;
    // 1. improvements and owner
    for (int i = 10; i >= 0; --i) cout << "|" << getImprovementLine(i);
    // 2. divider -------
    cout << "|" << endl;
    for (int i = 10; i >= 0; --i) cout << "|" << getDivider(b->getSquare(i));
    // 3. square name
    cout << "|" << endl;
    for (int i = 10; i >= 0; --i) cout << "|" << left << setw(7) << formatName(b->getSquare(i)->getName());
    cout << "|" << endl;
    // 4. players on this square
    for (int i = 10; i >= 0; --i) cout << "|" << left << setw(7) << getPlayersOnSquare(i);
    cout << "|" << endl;
    for (int i = 10; i >= 0; --i) cout << "|_______";
    cout << "|" << endl;
}
