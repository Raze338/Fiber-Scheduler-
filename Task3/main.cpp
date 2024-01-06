#include "context/context.hpp"
#include "fiber_class.hpp"
#include "scheduler_class.hpp"
#include "fiber_api.hpp"
#include <cstdint>
#include <iostream>


// Fiber function f1
void f1() {
    std::cout << "Fiber 1 before\n";
    std::cout << "Fiber 1: " << *(std::string *)get_data() << "\n"; 
    yield();
    std::cout << "Fiber 1 after\n"; 
    fiber_exit();
}
// Fiber function f2
void f2() {
    std::cout << "Fiber 2\n";
    std::cout << "Fiber 2: " << *(int *)get_data() << "\n"; 
    fiber_exit();
}

int main() {

    int* val = new int(10);
    std::string* string = new std::string("Hello");

    // Spawn both fibers
    spawn(f1, string);
    spawn(f2, val);

    // Call do_it
    do_it();
}