export module unownable;
import square;
import <string>;
using namespace std;

export void releaseRimCup();

export class Unownable : public Square {
 public:
  Unownable(string name, int index);
};

export class OSAP : public Unownable {  // OSAP
 public:
  OSAP(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};

export class Tuition : public Unownable { // Tuition
 public:
  Tuition(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};

export class SLC : public Unownable { // SLC
 public:
  SLC(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};

export class TimsLine : public Unownable {  // TimsLine
 public:
  TimsLine(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};

export class GoToTims : public Unownable {  // GoToTims
 public:
  GoToTims(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};

export class CoopFee : public Unownable { // CoopFee
 public:
  CoopFee(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};

export class NeedlesHall : public Unownable {  // NeedlesHall
 public:
  NeedlesHall(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};

export class GooseNesting : public Unownable {  // GooseNesting
 public:
  GooseNesting(string name, int index);
  void landAt(Player &p, int sum = 0) override;
};
