module square;
import <string>;
using namespace std;

Square::Square(string name, int index): name{name}, index{index} {}

Square::~Square() {}

string Square::getName() {return name;} // getter

int Square::getIndex() {return index;}  // setter
