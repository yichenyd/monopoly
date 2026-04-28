export module dice;
import <utility>;
import <random>;

using namespace std;

export class Dice {
    default_random_engine rng{1};

 public:
    Dice();
    explicit Dice(unsigned int seed);
    pair<int, int> roll();
    pair<int, int> roll(int die1, int die2);
};
