module academicbuilding;
import <iostream>;
import <memory>;
import board;
import player;
using namespace std;

AcademicBuilding::AcademicBuilding(string name, int index, int purchaseCost, string monopolyBlock, int improvementCost, vector<int> rent, void* boardPtr):
  Ownable{name, index, purchaseCost},
  boardPtr{boardPtr},
  monopolyBlock{monopolyBlock},
  improvementCost{improvementCost},
  numImprovements{0},
  tuition{rent} {}

int AcademicBuilding::getImprovements() const {return numImprovements;} // getter

void AcademicBuilding::setImprovements(int improvements) {  // setter
  // there can only be 0 to 5 improvements
  if (improvements < 0) {
    numImprovements = 0;
  } else if (improvements > 5) {
    numImprovements = 5;
  } else {
    numImprovements = improvements;
  }
}

int AcademicBuilding::getImprovementCost() const {return improvementCost;}  // gets the improvement cost

void AcademicBuilding::addImprovements() {
  // can only add improvements if the number of improvements is less than 5
  if (numImprovements < 5) {
    ++numImprovements;
    owner->modifyMoney(-improvementCost);
  }
}

void AcademicBuilding::sellImprovements() {
  // can only sell improvements if the number of improvements is greater than 0
  if (numImprovements > 0) {
    --numImprovements;
    owner->modifyMoney(improvementCost / 2);
  }
}

void AcademicBuilding::mortgage() {
  // if there still exists improvements, display message prompting user to sell the improvements before mortgaging
  if (numImprovements > 0) {
    cout << "You need to sell improvements before mortgaging." << endl;
    return;
  }
  Ownable::mortgage();
}

string AcademicBuilding::getBlock() const {return monopolyBlock;} // get the name of the monopoly block

int AcademicBuilding::getTotalImprovementCost() { // calculates the total improvement cost
  return numImprovements * improvementCost;
}

int AcademicBuilding::calculateFee(int sum) {
  // if mortgaged or does not have an owner, return 0
  if (isMortgaged() || owner == nullptr) return 0;

  // if there exists improvements, return the fee amount corresponding to the amount of improvements
  if (numImprovements > 0) return tuition[numImprovements];

  // check if all buildings in the monopoly is owned by a single player
  Board* board = static_cast<Board*>(boardPtr);
  bool allMonopolyOwned = true;
  for (int i = 0; i < 40; ++i) {
    auto square = board->getSquare(i);
    if (square->isAcademic()) {
      auto ab = static_pointer_cast<AcademicBuilding>(square);
      if (ab->getBlock() == monopolyBlock) {
        if (ab->getOwner() != owner) {
          allMonopolyOwned = false; // if even only one of the buildings in monopoly is owned by another player, break
          break;
        }
      }
    }
  }
  if (allMonopolyOwned) return tuition[0] * 2;  // if all buildings in monopoly is owned, return double the fee
  else return tuition[0]; // else return regular fee
}
