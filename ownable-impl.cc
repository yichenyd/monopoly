module ownable;
import <iostream>;
using namespace std;

Ownable::Ownable(string name, int index, int purchaseCost):
  Square{name, index}, owner{nullptr}, purchaseCost{purchaseCost}, mortgaged{false} {}

Player* Ownable::getOwner() const {return owner;}   // getter

void Ownable::setOwner(Player* p) {owner = p;}  // setter

bool Ownable::isOwned() const {return owner != nullptr;}  // getter

bool Ownable::isMortgaged() const {return mortgaged;} // getter

void Ownable::setMortgaged(bool status) {mortgaged = status;} // setter

int Ownable::getCost() const {return purchaseCost;} // getter

void Ownable::mortgage() {
  if (!owner || mortgaged) return;  // if not owned or already mortgaged, return nothing
  // else
  mortgaged = true;
  owner->modifyMoney(purchaseCost / 2); // owner gets half the purchaseCost
  cout << owner->getName() << " mortgaged " << getName() << " for $" << (purchaseCost / 2) << endl; // display message
}

void Ownable::unmortgage() {
  if (!owner || !mortgaged) return; // if not owned or not mortgaged, return nothing
  
  int unmortgageCost = purchaseCost * 0.6;  // unmortgageCost is 60% of the purchaseCost

  // if the owner does not have enough money
  if (owner->getMoney() < unmortgageCost) {
    cout << "Unmortgage Cost: " << unmortgageCost << " | Player currently has $" << owner->getMoney() << "." << endl;
    cout << owner->getName() << " does not have enough money to unmortgage " << getName() << endl;
  }

  // if the owner has enough money
  if (owner->getMoney() >= unmortgageCost) {
    mortgaged = false;
    owner->modifyMoney(-unmortgageCost);
    cout << owner->getName() << " successfully unmortgaged " << getName() << " for $" << unmortgageCost << endl;
    cout << "Player now has $" << owner->getMoney() << "." << endl;
  }
}

void Ownable::landAt(Player& p, int sum) {
  // property is not owned
  if (!isOwned()) cout << getName() << " is unowned. Purchase cost: $" << purchaseCost << endl; // if not owned, display message

  // property is owned
  else if (owner != &p && !mortgaged) { // if the player does not own the property and the property is not mortgaged
    int fee = calculateFee(sum);
    cout << getName() << " is owned by " << owner->getName() << ". Pay $" << fee << endl;
    p.modifyMoney(-fee);
    owner->modifyMoney(fee);
    cout << "Fee has been successfully paid to the owner." << endl;
  }
}
