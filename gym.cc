export module gym;
import ownable;
import <string>;
using namespace std;

export class Gym: public Ownable {
 public:
  Gym(string name, int index);
  int calculateFee(int sum) override; // gym takes in the sum of the rolls into fee calculation
};
