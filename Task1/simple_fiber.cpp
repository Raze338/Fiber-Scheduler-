#include "context/context.hpp"
#include <iostream>


int main() {
    volatile int x = 0;

    // Save the current context
    Context c;
    get_context(&c);

    std::cout << "a message\n";

    // Check the condition
    if (x == 0) {
        x = x + 1;

        // Restore the context
        set_context(&c);
    } 
}
