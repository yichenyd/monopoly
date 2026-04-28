export module board;

import <vector>;
import <memory>;
import square;

using namespace std;

export class Board {
    vector<shared_ptr<Square>> squares; // shared ptr for squares

 public:
    Board();
    ~Board() = default;

    shared_ptr<Square> getSquare(int index);    // gets the index of the square

    const vector<shared_ptr<Square>>& getSquares() const;   // gets squares
};
