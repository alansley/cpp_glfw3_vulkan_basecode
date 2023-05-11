// As C++ doesn't have interfaces, we get the same result by proving an abstract class
class IDemo
{
protected:
    // Private constructor so you can never instantiate a naked instance of IDemo - you can only an instantiate a class that DERIVES from IDemo
    IDemo() = default;

    // We need to declare a destructor here or derived classes can't have one
    //~IDemo() { }

    bool setupHasExecuted = false;

public:
    virtual ~IDemo() {}

    // Pure virtual methods that MUST be overriden by classes that inherit from this IDemo abstract class
    virtual void setup()     = 0;
    virtual void drawFrame() = 0;
    virtual void teardown()  = 0;

};