module dice;
import <utility>;
import <random>;
import <chrono>;

using namespace std;

Dice::Dice() {
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    rng = default_random_engine{seed};
}

Dice::Dice(unsigned int seed) {
    rng.seed(seed);
}

std::pair<int, int> Dice::roll() {
    int die1 = (rng() % 6) + 1;
    int die2 = (rng() % 6) + 1;
    return {die1, die2};
}

std::pair<int, int> Dice::roll(int die1, int die2) {
    return {die1, die2};
}
