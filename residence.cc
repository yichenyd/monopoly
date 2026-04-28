export module residence;
import ownable;
import <string>;
using namespace std;

export class Residence: public Ownable {
 public:
  Residence(string name, int index);
  int calculateFee(int sum) override; // takes the default sum = 0, as sum is only used for gyms
};
