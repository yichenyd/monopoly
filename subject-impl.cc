module subject;
import observer;

Subject::~Subject() {}

void Subject::attach(Observer* o) {
    observers.push_back(o); // attach new observer
}

void Subject::detach(Observer* o) {
    for (auto it = observers.begin(); it != observers.end(); ++it) {    // detach an observer using iterator
        if (*it == o) {
            observers.erase(it);
            break;
        }
    }
}

void Subject::notifyObservers() {   // calls notify() on all observers
    for (auto o : observers) {
        o->notify();
    }
}
