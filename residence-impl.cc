module residence;
using namespace std;

Residence::Residence(string name, int index): Ownable{name, index, 200} {}

int Residence::calculateFee(int sum) {
  // if not owned, return 0
  if (!owner) return 0;

  // else, return 25 * number of residences owned
  return owner->getResidenceCount() * 25; // fee for residences depend on the number of residences owned by the owner
}
