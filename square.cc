export module square;
import <string>;
export import player;
using namespace std;

export class Square {
  string name;
  int index;

 public:
  Square(string name, int index);
  virtual ~Square();

  string getName(); // gets the name of the square
  int getIndex(); // gets the index of the square (0 - 39)
  virtual bool isAcademic() const {return false;} // virtual, used to check if square is academic - improvement related 
  virtual void landAt(Player &p, int sum = 0) = 0;  // virtual, used to define actions after player lands on a square
};
