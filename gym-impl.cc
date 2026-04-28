module gym;
using namespace std;

Gym::Gym(string name, int index): Ownable{name, index, 150} {}

int Gym::calculateFee(int sum) {  // takes the sum of rolls for fee calculation
  // if not owned, return 0
  if (!owner) return 0;

  // fee depends on the number of gyms owned by the owner and the rollSum which is passed by value
  int count = owner->getGymCount();
  switch (count) {
    // if 1 gym is owned, fee is 4 * rollSum
    case 1: return sum * 4;
    // if 2 gyms are owned, fee is 10 * rollSum
    case 2: return sum * 10;
    default: return 0;
  }
}
