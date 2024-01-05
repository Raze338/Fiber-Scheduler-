#include "context/context.hpp"
#include <iostream>


// Fiber "foo" function
void foo() {
    std::cout << "you called foo\n";
    std::exit(0);
}

int main() {
    
    // Allocate space for the stack
    char data[4096];

    // Set up the stack pointer
    uintptr_t sp = reinterpret_cast<uintptr_t>(data + sizeof(data));
    sp = (sp & -16L); // Align to 16 bytes
    sp -= 128; // Adjust for the Red Zone
    char* stack_pointer = reinterpret_cast<char*>(sp);

    // Create an empty context
    Context c;
    c.rip = reinterpret_cast<void*>(&foo);
    c.rsp = stack_pointer;

    // Set up the initial context for the fiber
    set_context(&c);
}