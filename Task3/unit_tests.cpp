#include "context/context.hpp"
#include "simpletest/simpletest.h"
#include "fiber_class.hpp"
#include "scheduler_class.hpp"
#include "fiber_api.hpp"
#include <cstdint>
#include <iostream>

char const * groups[] = {
"fiber_test",
};

// FIBER FUNCTIONS

// Fiber function f1
void f1() {
    ((std::string*)get_data()) -> push_back('1'); 
    yield();
    ((std::string*)get_data()) -> push_back('2'); 
    fiber_exit();
}

// Fiber function f2
void f2() {
    ((std::string*)get_data()) -> push_back('3'); 
    yield();
    ((std::string*)get_data()) -> push_back('4'); 
    fiber_exit();
}

// Fiber function f3
void f3() {
    ((std::string*)get_data()) -> push_back('5'); 
    fiber_exit();
}

// Function that adds 2 
void add_2() {
    int* val = (int*)get_data();
    (*val)+= 2;
    fiber_exit();
}

// Function that subtracts 5 then adds 2
void sub_5_add_2() {
    int* val = (int*)get_data();
    (*val)-= 5;
    (*val)+= 2;
    fiber_exit();
}

// Function that spawns a task from within
void task() {
    int d = 10;
    int* dp = &d;
    spawn(add_2, dp);
    fiber_exit();
}

// UNIT TESTS

// Testing by adding 2 to the initial value
DEFINE_TEST_G(adding, fiber_test) {
    int d = 10;
    int* dp = &d;
    spawn(add_2, dp);
    do_it();
    TEST_MESSAGE(d == 12, "function was not called");
}

// Test for a large amount of spawns
DEFINE_TEST_G(largeSpawn, fiber_test) {
    int d = 10;
    int* dp = &d;

    for (int i = 0; i < 5000; i++) {
        spawn(add_2, dp);
    }

    do_it();
    TEST_MESSAGE(d == 10010, "function was not called");
}

// Test for 2 different spawns
DEFINE_TEST_G(mixSpawn, fiber_test) {
    int d = 10;
    int* dp = &d;


    for (int i = 0; i < 5000; i++) {
        spawn(add_2, dp);
        spawn(sub_5_add_2, dp);
    }

    do_it();
    TEST_MESSAGE(d == -4990, "function was not called");
    std::cout << d;
}

// Testing for yield accuracy
DEFINE_TEST_G(yielding, fiber_test) {
    std::string str;
    std::string* string = &str;

    spawn(f1, string);
    spawn(f2, string);
    spawn(f3, string);

    do_it();
    TEST_MESSAGE(str == "13524", "function was not called");
}

// Testing using the sub_5_add_2 function
DEFINE_TEST_G(sub_5_add_2, fiber_test) {
    int d = 10;
    int* dp = &d;
    spawn(sub_5_add_2, dp);
    do_it();
    TEST_MESSAGE(d == 7, "function was not called");
}

// Testing using task (spawn) function
DEFINE_TEST_G(task, fiber_test) {
    int d = 10;
    int* dp = &d;

    spawn(task, dp);
    do_it();
    
    TEST_MESSAGE(d == 10, "function was not called");
}


int main() {

    bool pass = true;
    for (auto group : groups) {
        pass &= TestFixture::ExecuteTestGroup(group, TestFixture::Verbose);
    }
    return pass ? 0 : 1;
}
