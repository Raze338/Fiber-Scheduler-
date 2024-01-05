#include "context/context.hpp"
#include <cstdint>
#include <iostream>

Context main_c;

// Fiber function foo
void foo() {
    std::cout << "you called foo\n";
    set_context(&main_c);
}

// Fiber function goo
void goo() {
    std::cout << "you called goo\n";
    set_context(&main_c);
}

int main() {

    // Allocate space for the stacks
    char foo_data[4096];
    char goo_data[4096];

    // Set up stack pointers for foo and goo
    uintptr_t foo_sp = reinterpret_cast<uintptr_t>(foo_data + sizeof(foo_data));
    foo_sp = (foo_sp & -16L); // Align to 16 bytes
    foo_sp -= 128;            // Adjust for the Red Zone
    char *foo_stack_pointer = reinterpret_cast<char *>(foo_sp);

    uintptr_t goo_sp = reinterpret_cast<uintptr_t>(goo_data + sizeof(goo_data));
    goo_sp = (goo_sp & -16L); // Align to 16 bytes
    goo_sp -= 128;            // Adjust for the Red Zone
    char *goo_stack_pointer = reinterpret_cast<char *>(goo_sp);

    // Global contexts for foo and goo
    Context foo_context, goo_context;

    // Create contexts for foo and goo
    foo_context.rip = reinterpret_cast<void *>(&foo);
    foo_context.rsp = foo_stack_pointer;

    goo_context.rip = reinterpret_cast<void *>(&goo);
    goo_context.rsp = goo_stack_pointer;

    volatile int x = 0;
    get_context(&main_c);
    // Set up the initial context for the first fiber (foo)

    if (x == 0) {
        x++;
        set_context(&foo_context);

    } else if (x == 1) {
        x++;
        set_context(&goo_context);
    }
}