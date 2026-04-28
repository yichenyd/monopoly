module unownable;
import player;
import <iostream>;
import <random>;
import <vector>;
import <chrono>;

using namespace std;

// Random logic and seed
static std::default_random_engine rng{
    static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count())
};
void setRandomSeed(unsigned seed) {
    rng.seed(seed);
}

Unownable::Unownable(string name, int index): Square{name, index} {}

OSAP::OSAP(string name, int index): Unownable{name, index} {}

Tuition::Tuition(string name, int index): Unownable{name, index} {}

SLC::SLC(string name, int index): Unownable{name, index} {}

TimsLine::TimsLine(string name, int index): Unownable{name, index} {}

GoToTims::GoToTims(string name, int index): Unownable{name, index} {}

CoopFee::CoopFee(string name, int index): Unownable{name, index} {}

NeedlesHall::NeedlesHall(string name, int index): Unownable{name, index} {}

GooseNesting::GooseNesting(string name, int index): Unownable{name, index} {}

static int totalRimCups = 0;

void OSAP::landAt(Player& p, int sum) { // sum is defaulted to 0 as it's only used for gyms
    cout << "Landed on OSAP. You collected $200!" << endl;
    p.modifyMoney(200);
}

void SLC::landAt(Player& p, int sum) {  // sum is defaulted to 0 as it's only used for gyms
    cout << p.getName() << " landed on SLC." << endl;
    
    // 1% chance the player gets the cup
    if (totalRimCups < 4 && (rng() % 100 == 0)) {
        cout << "Lucky! You found a Roll Up the Rim cup!" << endl;
        p.addRimCup(); 
        totalRimCups++;
    }

    // SLC probabilities of sending player to elsewhere
    int res = (rng() % 24) + 1;
    if (res <= 3) { // 1/8
        p.move(-3); 
        cout << "Backwards 3 steps!" << endl;
    } else if (res <= 7) { // 1/6
        p.move(-2); 
        cout << "Backwards 2 steps!" << endl;
    } else if (res <= 11) { // 1/6
        p.move(-1); 
        cout << "Backwards 1 step!" << endl;
    } else if (res <= 14) { // 1/8
        p.move(1); 
        cout << "Forwards 1 step!" << endl;
    } else if (res <= 18) { // 1/6
        p.move(2); 
        cout << "Forwards 2 steps!" << endl;
    } else if (res <= 22) { // 1/6
        p.move(3); 
        cout << "Forwards 3 steps!" << endl;
    } else if (res == 23) { // 1/24
        cout << "Go to DC Tims Line!" << endl;
        p.moveTo(10); 
        p.resetTimsLineTurn();
        p.setTurnsInTimsLine(1);
    } else if (res == 24) { // 1/24
        p.moveTo(0); 
        cout << "Advance to Collect OSAP!" << endl;
    }
}

void NeedlesHall::landAt(Player& p, int sum) {  // sum is defaulted to 0 as it's only used for gyms
    cout << p.getName() << " landed on Needles Hall." << endl;
    
    // 1% chance the player gets the cup
    if (totalRimCups < 4 && (rng() % 100 == 0)) {
        p.addRimCup();
        totalRimCups++;
    }

    // Neddles Hall probabilities
    int res = (rng() % 18) + 1;
    if (res == 1) p.modifyMoney(-200);
    else if (res <= 3) p.modifyMoney(-100);
    else if (res <= 6) p.modifyMoney(-50);
    else if (res <= 12) p.modifyMoney(25);
    else if (res <= 15) p.modifyMoney(50);
    else if (res <= 17) p.modifyMoney(100);
    else p.modifyMoney(200);
}

void Tuition::landAt(Player& p, int sum) {  // sum is defaulted to 0 as it's only used for gyms
    cout << "Tuition! Choose one option: 1. Pay $300 | 2. Pay 10% of total assets ($" << p.getNetWorth()*0.1 << "): ";  // display message and take input for choice after
    int choice;
    if (!(cin >> choice)) choice = 1;   // if fails to read input to choice, default choice is 1
    if (choice == 1) {
        p.modifyMoney(-300);
    } else {
        p.modifyMoney(-(p.getNetWorth() * 0.1));
    }
}

void TimsLine::landAt(Player& p, int sum) { // sum is defaulted to 0 as it's only used for gyms
    cout << "You are at the DC Tims Line (Just Visiting)." << endl; // display message only, nothing happens if they just landed on it
}

void GooseNesting::landAt(Player& p, int sum) { // sum is defaulted to 0 as it's only used for gyms
    cout << "Goose Nesting! You've been attacked by a goose!" << endl; // display message only, nothing happens
}

void GoToTims::landAt(Player& p, int sum) { // sum is defaulted to 0 as it's only used for gyms
    cout << "Go to Tims! Move to DC Tims Line." << endl; 
    p.moveTo(10); // player moves to Tims Line
    p.resetTimsLineTurn();
}

void CoopFee::landAt(Player& p, int sum) { // sum is defaulted to 0 as it's only used for gyms
    cout << "Player paid a $150 Coop Fee." << endl; 
    p.modifyMoney(-150); // player pays $150 if landed on CoopFee
}

void releaseRimCup() { // change totalRimCups when a cup has been used
    if (totalRimCups > 0) {
        totalRimCups--;
    }
}
