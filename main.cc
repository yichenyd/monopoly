import <iostream>;
import <string>;
import <memory>;
import <vector>;
import <sstream>;
import gamecontroller;
import player;
import textobserver;

using namespace std;

void printInstructions() {
    cout << "============================================" << endl;
    cout << "            Welcome to Watopoly!            " << endl;
    cout << "============================================" << endl;
    cout << "Commands for your turn:" << endl;
    cout << "  next" << endl;
    cout << "  trade <target> <give> <receive>" << endl;
    cout << "  improve <property> buy/sell" << endl;
    cout << "  mortgage <property>" << endl;
    cout << "  unmortgage <property>" << endl;
    cout << "  save <file>" << endl;
    cout << "  load <file>" << endl;
    cout << "  bankrupt" << endl;
    cout << "  assets" << endl;
    cout << "  all" << endl;
    cout << "  quit" << endl;
    cout << "============================================" << endl;
}

int main() {
    // Initializing...
    auto controller = make_unique<GameController>();
    auto view = make_unique<TextObserver>(controller.get());
    printInstructions();

    // Asks if loading files
    cout << "Load an existing game? (y/n): ";
    char choice; 
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        string file; 
        cout << "Enter save file: ";
        cin >> file;
        if (!controller->loadGame(file)) {
            cout << "Failed to load " << file << endl;
            return 1;
        }
    } else {
        // No loaded files, start new game
        // 1. stores numbers of players
        int numPlayers;
        while (true) {
            cout << "Enter number of players (2-6): ";
            if (cin >> numPlayers && numPlayers >= 2 && numPlayers <= 6) break;
            // Clearing the cin trash if user inputs is wrong
            cin.clear();
            string dump; 
            getline(cin, dump);
            cout << "Invalid input. Please enter a number between 2 and 6." << endl;
        }

        // 2. Asks for game pieces selection
        vector<char> selectedPieces; 
        vector<char> available = {'G', 'B', 'D', 'P', 'S', '$', 'L', 'T'};
        // User chooses pieces and once a piece is chosen its also taken away
        for (int i = 0; i < numPlayers; ++i) {
            int playerChoice;
            while (true) {
                cout << "Player " << (i + 1) << ", choose your piece:\n";
                for (int j = 0; j < (int)available.size(); ++j) {
                    cout << (j + 1) << ". " << available[j] << "  ";
                }
                cout << "\nEnter number: ";
                if (cin >> playerChoice && playerChoice >= 1 && playerChoice <= (int)available.size()) {
                    char selected = available[playerChoice - 1]; 
                    selectedPieces.push_back(selected);
                    available.erase(available.begin() + (playerChoice - 1)); 
                    break;
                } else {
                    // Clearing trash if input not correct
                    cin.clear();
                    string trash; 
                    getline(cin, trash);
                    cout << "Invalid choice. Please pick a number from the list.\n";
                }
            }
        }

        // 3. Initializes the game with number of players and their selected pieces
        controller->initGame(numPlayers, selectedPieces);
    }

    // Asking for testing mode
    bool testingMode = false;
    char testChoice;
    cout << "Enable testing mode? (y/n): ";
    cin >> testChoice;
    if (testChoice == 'y' || testChoice == 'Y') {
        testingMode = true;
        cout << "Testing mode ENABLED. You can now use 'roll <die1> <die2>'." << endl;
    } else {
        cout << "No testing mode, dices are auto rolled, please only use next command." << endl;
    }
    
    string cmd;
    bool turnStarted = false;
    bool hasRolled = false;

    // Game loop
    while (true) {
        // Get which player is playing right now
        int curIdx = controller->getCurrentPlayerIndex();
        Player* currentPlayer = controller->getPlayer(curIdx);
        
        // Check if a new round has begin
        if (!turnStarted) {
            cout << "\n-> Player " << (curIdx + 1) << " (" << currentPlayer->getPiece() << ")'s turn ---" << endl;
            // Check for Testing mode
            if (!testingMode) {
                controller->rollDice(); 
                hasRolled = true;
            } else {
                cout << "Testing mode: Please enter 'roll <d1> <d2>'" << endl;
                hasRolled = false;
            }
            turnStarted = true;
        }
        cout << "\n[" << currentPlayer->getName() << "] Enter command: ";
        if (!(cin >> cmd)) break;
        // Commands for users
        if (cmd == "roll" && testingMode) {
            if (hasRolled) {
                cout << "You have already rolled this turn! Enter 'next' to end your turn." << endl;
            } else {
                string line;
                getline(cin, line);
                stringstream ss(line);
                int d1, d2;
                if (ss >> d1 >> d2) {
                    controller->rollDice(d1, d2);
                }
                hasRolled = true;
            }
        } else if (cmd == "next") {
            controller->nextTurn();
            turnStarted = false; 
            hasRolled = false;
        } else if (cmd == "save") {
            string file;
            cin >> file;
            if (controller->saveGame(file)) {
                cout << "Game saved to " << file << endl;
            } else {
                cout << "Failed to save " << file << endl;
            }
        } else if (cmd == "trade") {
            string target, give, receive;
            if (!(cin >> target >> give >> receive)) {
                cin.clear(); 
                getline(cin, cmd);
                continue;
            }
            controller->trade(target, give, receive);
        } else if (cmd == "improve") {
            string prop, action;
            cin >> prop >> action;
            controller->improveProperty(prop, (action == "buy"));
        } else if (cmd == "mortgage") {
            string prop; cin >> prop;
            controller->mortgageProperty(prop);
        } else if (cmd == "unmortgage") {
            string prop; cin >> prop;
            controller->unmortgageProperty(prop);
        } else if (cmd == "bankrupt") {
            controller->declareBankruptcy();
            turnStarted = false;
        } else if (cmd == "assets") {
            Player* p = controller->getPlayer(controller->getCurrentPlayerIndex());
            if (p != nullptr) {
                cout << p->getName() << " has $" << p->getMoney() << " (net worth $" << p->getNetWorth() << ")" << endl;
                cout << p->getName() << " owns " << p->getPropertyCount() << " properties" << endl;
            }
        } else if (cmd == "all") {
            controller->getState();
        } else if (cmd == "quit") {
            cout << "Exiting Watopoly. Goodbye!" << endl;
            break;
        } else {
            cout << "Unknown command. Try: next, trade, improve, mortgage, bankrupt, assets." << endl;
        }

        if (controller->checkWin()) break;
    }
    return 0;
}
