#include "IDemo.hpp"

class HelloTriangleDemo : public IDemo
{
public:
    // Constructor - by default we'll call the setup method automatically
    HelloTriangleDemo(bool performSetupDuringConstruction = true)
	{ 
        if (performSetupDuringConstruction) { HelloTriangleDemo::setup(); }
    }

    // Destructor that automatically calls teardown
    ~HelloTriangleDemo() { HelloTriangleDemo::teardown();  }

    // Perform any setup operations we need here
    void setup() override
    {
        if (setupHasExecuted)
        {            
	        std::cout << "Asked to execute the setup method but it's already been executed!" << std::endl;
            return;
        }
        
        std::cout << "Executing setup..." << std::endl;

        // Do stuff...

        setupHasExecuted = true;
    }

    // Method to draw the frame
    void drawFrame() override
    {
        if (!setupHasExecuted) { std::cout << "drawFrame method was called but our `setupHasExecuted` flag is false - bailing!" << std::endl; }

        std::cout << "Executing drawFrame..." << std::endl;
    }

    // Teardown method - this can be called manually, or will be called automatically in the destructor
    void teardown() override
    {
        if (!setupHasExecuted)
        {
	        std::cout << "teardown method was called but our `setupHasExecuted` flag was false - bailing!";
            return;
        }

        // We'll flip the flag immediately so that we don't accidentally try to teardown on sequential frames if we stuff something up
        setupHasExecuted = false;
    	std::cout << "Executing teardown..." << std::endl;        
    }
};
