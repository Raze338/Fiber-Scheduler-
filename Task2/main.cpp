#include "context/context.hpp"
#include "fiber_class.hpp"
#include "scheduler_class.hpp"
#include "fiber_api.hpp"
#include <cstdint>
#include <iostream>

// Function f1
void f1() {
    std::cout << "Fiber 1: " << *(std::string *)get_data(); 
    fiber_exit();
}

// Function f2
void f2() {
    std::cout << "Fiber 1: " << *(int *)get_data() << "\n" ; 
    fiber_exit();
}

int main() {

    int* val = new int(10);
    std::string* string = new std::string("Hello\n");

    // Spawn both fibers
    spawn(f1, string);
    spawn(f2, val); 

    // call do_it
    do_it();
}