export module subject;

import <vector>;
import <algorithm>;
import observer;

using namespace std;

export class Subject {  // abstract
    vector<Observer*> observers;

 public:
    virtual ~Subject() = 0; // pure virtual destructor
    void attach(Observer* o);   // attach an observer for notifications
    void detach(Observer* o);   // detach an observer
    void notifyObservers();     // calls notify() on all observers currently attached
};
