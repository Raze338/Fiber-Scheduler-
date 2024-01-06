# fiber_scheduler

This Repo is associated with the "UFCFWR-15-3 Advanced Systems Programming" Assignment.

## Table of Contents

- [About](#about)
- [Getting Started](#getting-started)
- [Tasks](#tasks)
    - [Task 1](#task-1)
        - [Review](#review)
        - ["simple_fiber.cpp" Breakdown](#simple_fibercpp-breakdown)
        - ["foo.cpp" Breakdown](#foocpp-breakdown)
        - ["foogoo.cpp" Breakdown](#foogoocpp-breakdown)
        - [Output](#output)

    - [Task 2](#task-2)
        - [Review](#review-1)
        - [Fiber API](#fiber-api)
        - [Fiber Class Breakdown](#fiber-class-breakdown)
        - [Scheduler Class Breakdown](#scheduler-class-breakdown)
        - [Unit Testing](#unit-testing)
        - [Output](#output-1)

    - [Task 3](#task-3)
        - [Review](#review-2)
        - [Fiber API](#fiber-api-1)
        - [Fiber Class Breakdown](#fiber-class-breakdown-1)
        - [Scheduler Class Breakdown](#scheduler-class-breakdown-1)
        - [Unit Testing](#unit-testing-1)
        - [Output](#output-2)



## About

This assignment focuses on creating a lightweight runtime that supports cooperative multitasking. The assignment emphasizes the use of fibers in cooperation with a scheduler to run tasks in a round-robin fashion.

## Getting Started

To run the Tasks in this assignment, use the following commands:

Acessing tasks:

~~~cpp
$ cd Task<task number>
~~~

Task 1:

simple_fiber.cpp
~~~cpp
$ clang++ simple_fiber.cpp -o main; ./main
~~~
foo.cpp
~~~cpp
$ clang++ foo.cpp context/context.s -o main; ./main
~~~
foogoo.cpp
~~~cpp
$ clang++ foogoo.cpp context/context.s -o main; ./main
~~~

Task 2 & 3:

main.cpp
~~~cpp
$ clang++ main.cpp fiber_api.cpp context/context.s -o main; ./main
~~~

unit_tests.cpp
~~~cpp
$ clang++ unit_tests.cpp fiber_api.cpp simpletest/simpletest.cpp context/context.s -o main; ./main
~~~

## Async Await And Promises

Asynchronous programming paradigms are used to efficiently handle I/O bound operations and improve code readability. Understanding these concepts are important when working with fiber scheduling programs. 

### Promises

Promises are patterns used to manage asynchronous operations where it represents a value that might be available now, in the future, or never. These are represented in 3 states: Pending, Resolved, and Rejected.

Making a Promise would require conditions for every state it reaches, being more lengthy to work with and generally being less readable than Async/Await.

### Async/Await

Async/Await is a syntactic sugar that is built on Promises, making the asynchronous code behave and look like synchronous code, making the process of working with promises simpler.

Using Async/await would usually only require a condition to handle errors and thats it, making it more readable and simpler to use.


Cooperative multitasking is often involves managing asynchronous tasks effectively, which is why these concepts are useful when making the design choices for a fiber scheduler.


## Tasks

### Task 1

#### Review 
-Task 1 explores the implementation of a basic fiber system, using the 'context' library to demonstrate context switching. 

This is then further developed by creating a fiber with its own stack and context, as well as demonstrating it during cooperative multitasking.

---

#### "simple_fiber.cpp" Breakdown

The Volatile Variable:

~~~cpp
volatile int x = 0;
~~~

The 'volatile' variable is used here to prevent the compiler from performing optimizations on the variable, which would cause the condition on line 15 to always be true.

---

Saving Current Context:

~~~cpp
Context c;
get_context(&c);
~~~

This block of code demonstrates the use of the 'Context' library by creating an instance 'c', and using the get_context function to save the current context.

---

Condition Check And Restoring Context:

~~~cpp
// Check the condition
if (x == 0) {
    x = x + 1;

    // Restore the context
    set_context(&c);
} 
~~~

In this block of code, if the condition is true, the program would "reset" itself to the previously saved context. The set_context function is used to restore that saved context, causing the program to go back to the point where the context was save (right after the use of get_context).


---

#### "foo.cpp" Breakdown

Fiber "foo":

~~~cpp
void foo() {
    std::cout << "you called foo\n";
    std::exit(0);
}
~~~

This is the Fiber funciton "foo", which prints a message and terminates the program after it is fully executed. Without using 'std::exit(0)' as a terminator, a segmentation fault would occur due to the program continuing execution without proper cleanup.

Stack Allocation and Stack Pointer:

~~~cpp
// Allocate space for the stack
    char data[4096];

    // Set up the stack pointer
    uintptr_t sp = reinterpret_cast<uintptr_t>(data + sizeof(data));
    sp = (sp & -16L); // Align to 16 bytes
    sp -= 128; // Adjust for the Red Zone
    char* stack_pointer = reinterpret_cast<char*>(sp);
~~~

Space for the stack and the stack pointer for the fiber is setup, being aligned to 16 bytes, and adjusted for the "Red Zone" as per x86-64 System V ABI.


Context Setup and context switching:

~~~cpp
// Create an empty context
    Context c;
    c.rip = reinterpret_cast<void*>(&foo);
    c.rsp = stack_pointer;

    // Set up the initial context for the fiber
    set_context(&c);
~~~

This block of code creates an instance of the context structure 'c', and having the instruction pointer (rip) set to the address of "foo", while also having the stack pointer (rsp) set to the already made stack.

"set_context" is then used for the initial context switch which transfers control to the fucntion "foo", printing the message and exiting immediately.

---

#### "foogoo.cpp" Breakdown

"foogoo.cpp" is mainly similar to "foo.cpp" where a new function named "goo" is introduced, having its own stack and stack pointer just as "foo". Main differences will only be presented to avoid repetition.

Global context "main":

~~~cpp
Context main_c;
~~~

A global instance of context "main_c" is declared to store the main context.

---

Fibers "foo" and "goo":

~~~cpp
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
~~~

Both fibers do the same fucntion of printing a message as well as setting their context back to main after execution. Setting their context back to main serves the pupose of having them switch control based on the value of 'x' in the terminating condition below.

---

Main Context:

~~~cpp
volatile int x = 0;
    get_context(&main_c);
~~~

A volatile variable 'x' is used similarly to how it was used in "simple_fiber", as well as having the main context (main_c) initialised by saving the current context with "get_context".

---

Context Switch Condition:

~~~cpp
// Set up the initial context for the first fiber (foo)
    if (x == 0) {
        x++;
        set_context(&foo_context);
    } else if (x == 1) {
        x++;
        set_context(&goo_context);
    }
~~~

This block of code acts as a terminating condition when a context switch is performed based on the value of 'x'; where if x is 0, control would be switched to "foo", and if 'x' is 1, it would switch control to "goo" demonstrating cooperative multitasking between fibers and the main context.

---

#### Output


simple_fiber.cpp:

~~~cpp
a message
a message
~~~

---

foo.cpp:

~~~cpp
you called foo
~~~

---

foogoo.cpp:

~~~cpp
you called foo
you called goo
~~~

---
### Task 2

#### Review

-Task 2 further develops the fiber program into a "Fiber" class and a "Scheduler" class, making it into an API to manage fiber executions, as well as showcasing unit tests.

---

#### Fiber API

The Fiber API was made to make managing and executing the fibers created easy, avoiding the need to declare a global instance to create and use new fibers.

~~~cpp
// Global instance for scheduler 
Scheduler s;

// fiber_exit function
void fiber_exit() {
    s.fiber_exit();
}

// get_data function
void* get_data() {
    return s.get_data();
}

// spawn function
void spawn(void (*function)(), void *data) {
    s.spawn(new Fiber(function, data));
}

// do_it function
void do_it() {
    s.do_it();
}
~~~

---

#### "Fiber" Class Breakdown

Constructor:

~~~cpp
// Constructor that takes a function pointer (fiber function) and data
    Fiber(void (*fiberFunction)(), void* data = nullptr) {

        // Allocate space for the stack
        stack = new char[4096];

        // Set up stack pointer
        uintptr_t sp = reinterpret_cast<uintptr_t>(stack + 4096);
        sp = (sp & -16L);
        sp -= 128;
        stackPointer = reinterpret_cast<char*>(sp);

        // Set up the context
        context.rip = reinterpret_cast<void*>(fiberFunction);
        context.rsp = stackPointer;
        this->data = data;
    }
~~~

The Fiber constructor takes a function pointer (which is the fiber's entry point) and a data pointer associated with the fiber.

It consists of its own stack, as well as its own stack pointer(ensuring it is aligned and adjusted for "Red Zone"), and the setup for the context instruction(rip) pointer and stack pointer(rsp). "this->data = data" ensures that when a value is given to a fiber, it would be stored within that current fiber, allowing retrieval of that data using the "get_data" function.


Destructor:

~~~cpp
// Destructor to clean up allocated resources
    ~Fiber() {
        delete[] stack;
    }
~~~

The destructor ensures that once the fiber is out of scope or once it has completed executing, it deletes the stack to ensure that there would be no leaks, and that it is a clean process for freeing up resources.

"switchTo" function:

~~~cpp
// Function to switch to this fiber
    void switchTo() {
        set_context(&context);
    }
~~~

The "switchTo" function uses the "set_context" function to switch the execution context to the saved context of the fiber.

"get_data" function:

~~~cpp
// Function to retreive data from fiber
    void* get_data() {
        return data;
    }
~~~

This block of code is used to return the value of the data in the fiber.

---

#### "Scheduler" Class Breakdown

"spawn" function:

~~~cpp
// Spawn a new fiber
    void spawn(Fiber* f) {
        fibers.push_back(f);
    }
~~~

This block of code adds a new fiber to the end of the queue.

---

"do_it" function:

~~~cpp
void do_it() {
       // return here to re-enter scheduler
        get_context(&context);
        // If there are fibers in the queue, execute the next one
        if (!fibers.empty()) {
            current_fiber = fibers.front();
            fibers.pop_front();

            // jump to task
            current_fiber->switchTo();
        }
    }
~~~

The do_it function is the main execution loop for the scheduler, saving the current context, then checking if there are any fibers in the queue. If the condition is true, it would dequeue the next fiber and jumps to its task using the "switchTo" method.

---

"get_data" function:

~~~cpp
// Function to retrieve data
    void* get_data() {
        return (current_fiber -> get_data());
    }
~~~

This "get_data" function returns data from the currently executing fiber by using the "get_data" method of the "Fiber" class.

---

"fiber_exit" function:

~~~cpp
// terminates a fiber
    void fiber_exit() {
        // jump back to the scheduler 'loop'
        set_context(&context);
    }
~~~

The "fiber_exit" function is used to terminate the currently executed fiber and returning control to the schedueler using "set_context".

---

#### Unit testing

Unit testing is carried out using the "simpletest" library.

~~~cpp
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

~~~


---

#### Output

main.cpp:

~~~cpp
Fiber 1: Hello
Fiber 1: 10
~~~

unit_tests.cpp:

~~~cpp
Running all tests in groups [fiber_test].
Running [fiber_test/adding]: Passed 1 out of 1 tests in 5e-06 seconds
Running [fiber_test/largeSpawn]: Passed 1 out of 1 tests in 0.011806 seconds
Running [fiber_test/mixSpawn]-4990: Passed 1 out of 1 tests in 0.021488 seconds
Running [fiber_test/sub_5_add_2]: Passed 1 out of 1 tests in 2.3e-05 seconds
Running [fiber_test/task]: Passed 1 out of 1 tests in 7e-06 seconds
5 Tests finished. All 5 assertions are passing.
~~~

---
### Task 3

#### Review

-Task 3 involves adding a "yield" function to the already existing implementation of the fiber scheduler. Necessary additions and changes will be showcased in this section.

---

#### "Fiber" Class Breakdown

"yield" function:

~~~cpp
void yield(Fiber* f) {
        swap_context(&context, &f->context);
    }
~~~

The "yield" function makes the current fiber yield control to another fiber by using "swap_context", effectively being a simpler way of "set_context" and "get_context", allowing other fibers to run.

---

#### "Scheduler" Class Breakdown
~~~cpp
void yield() {
        if (!fibers.empty()) {
            Fiber* f = fibers.front();
            fibers.pop_front();
            fibers.push_back(current_fiber);
            current_fiber = f;
            fibers.back()-> yield(current_fiber);
        }
    }
~~~

This "yield" function makes the current fiber yield control to another fiber by removing the front fiber from the queue, then pushing the current fiber to the back, and setting the current fiber to the front, and calling "yield" on the last fiber to switch control. 

---

#### Unit Testing

The unit testing remains the same with the addition of the "yield" unit test.

~~~cpp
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

~~~

---

#### Output

main.cpp:

~~~cpp
Fiber 1 before
Fiber 1: Hello
Fiber 2
Fiber 2: 10
Fiber 1 after
~~~

unit_tests.cpp:

~~~cpp
Running all tests in groups [fiber_test].
Running [fiber_test/adding]: Passed 1 out of 1 tests in 5e-06 seconds
Running [fiber_test/largeSpawn]: Passed 1 out of 1 tests in 0.011329 seconds
Running [fiber_test/mixSpawn]-4990: Passed 1 out of 1 tests in 0.021049 seconds
Running [fiber_test/yielding]: Passed 1 out of 1 tests in 3.5e-05 seconds
Running [fiber_test/sub_5_add_2]: Passed 1 out of 1 tests in 3e-06 seconds
Running [fiber_test/task]: Passed 1 out of 1 tests in 5e-06 seconds
6 Tests finished. All 6 assertions are passing.
~~~