#include "context/context.hpp"
#include "fiber_class.hpp"
#include "scheduler_class.hpp"
#include "fiber_api.hpp"
#include <cstdint>
#include <iostream>


// Fiber function foo
void f1() {
    std::cout << "you called foo\n";
    std::cout << "Fiber 1: " << *(std::string *)get_data() << "\n"; 
    yield();
    std::cout << "You called foo after goo \n"; 
    fiber_exit();
}

void f2() {
    std::cout << "you called goo\n";
    std::cout << "Fiber 2: " << *(int *)get_data() << "\n"; 
    yield();
    std::cout << "You called goo after foo \n"; 
    fiber_exit();
}

int main() {

    int* val = new int(10);
    std::string* string = new std::string("Hello");

    spawn(f1, string);
    spawn(f2, val);

    do_it();
}