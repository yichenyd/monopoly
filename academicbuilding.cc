export module academicbuilding;
import ownable;
import <string>;
import <vector>;
using namespace std;

export class AcademicBuilding: public Ownable {
  void* boardPtr;  // void* to avoid circular dependency with board, replaced Player* to also avoid circular dependency with player
  string monopolyBlock;   // name of the monopoly block
  int improvementCost;  
  int numImprovements;
  vector<int> tuition;  // tuition array 0 - 5

 public:
  AcademicBuilding(string name, int index, int purchaseCost, string monopolyBlock, int improvementCost, vector<int> rent, void* boardPtr);
  void addImprovements(); // increments the number of improvements & modifies money
  void sellImprovements();  // decreases the number of improvements & modifies money
  int getImprovements() const override; // gets the number of improvements
  void setImprovements(int improvements); // sets the number of improvements
  int getImprovementCost() const; // gets the improvement cost

  string getBlock() const;
  bool isAcademic() const override {return true;}

  int calculateFee(int sum = 0) override; // takes the default sum = 0, as sum is only used for gyms

  void mortgage() override; // mortgage is overridden as for academicbuilding we have to check for improvements before mortgage
  int getTotalImprovementCost() override; // used for net worth calculation
};
