export module observer;

export class Observer {
 public:
    virtual ~Observer() = default;  // default virtual destructor
    virtual void notify() = 0;  // pure virtual, subclasses will implement to notify changes
};
