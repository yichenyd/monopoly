export module ownable;
import <string>;
import square;
using namespace std;

export class Ownable: public Square {
 protected:
  Player* owner = nullptr;
  int purchaseCost;
  bool mortgaged;

 public:
  Ownable(string name, int index, int purchaseCost);
  virtual ~Ownable() = default;

  Player* getOwner() const; // gets the owner
  void setOwner(Player* p); // sets the owner to p
  bool isOwned() const; // returns if the property is owned
  bool isMortgaged() const; // returns if the property is mortgaged
  void setMortgaged(bool status); // set the mortgaged status

  virtual void mortgage();  // virtual, handles mortgage
  virtual void unmortgage(); // virtual, handles unmortgage

  int getCost() const;  // gets the purchaseCost
  
  virtual int calculateFee(int sum = 0) = 0;  // pure virtual, handles the fee calculation for ownable properties

  virtual int getTotalImprovementCost() {return 0;}  // virtual, will be overridden only in academicbuilding
  virtual int getImprovements() const {return 0;}   // virtual, will be overridden only in academicbuilding

  void landAt(Player &, int sum = 0) override;  // virtual overidden, handles action after landing
};
