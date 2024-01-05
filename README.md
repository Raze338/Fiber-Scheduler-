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

~~~ruby
$ cd Task<task number>
~~~

Task 1:

simple_fiber.cpp
~~~ruby
$ clang++ simple_fiber.cpp -o main; ./main
~~~
foo.cpp
~~~ruby
$ clang++ foo.cpp context/context.s -o main; ./main
~~~
foogoo.cpp
~~~ruby
$ clang++ foogoo.cpp context/context.s -o main; ./main
~~~

For Task 2, it is essential to complie the simpletest.cpp file as well while running the code:

~~~ruby
$ clang++ main.cpp simpletest/simpletest.cpp -o main; ./main
~~~


## Tasks

### Task 1

#### Review 
-Task 1 explores the implementation of a basic fiber system, using the 'context' library to demonstrate context switching. 

This is then further developed by creating a fiber with its own stack and context, as well as demonstrating it during cooperative multitasking.

---

#### "simple_fiber.cpp" Breakdown

The Volatile Variable:

~~~ruby
volatile int x = 0;
~~~

The 'volatile' variable is used here to prevent the compiler from performing optimizations on the variable, which would cause the condition on line 15 to always be true.

---

Saving Current Context:

~~~ruby
Context c;
get_context(&c);
~~~

This block of code demonstrates the use of the 'Context' library by creating an instance 'c', and using the get_context function to save the current context.

---

Condition Check And Restoring Context:

~~~ruby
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

~~~ruby
void foo() {
    std::cout << "you called foo\n";
    std::exit(0);
}
~~~

This is the Fiber funciton "foo", which prints a message and terminates the program after it is fully executed. Without using 'std::exit(0)' as a terminator, a segmentation fault would occur due to the program continuing execution without proper cleanup.

Stack Allocation and Stack Pointer:

~~~ruby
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

~~~ruby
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

~~~ruby
Context main_c;
~~~

A global instance of context "main_c" is declared to store the main context.

---

Fibers "foo" and "goo":

~~~ruby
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

~~~ruby
volatile int x = 0;
    get_context(&main_c);
~~~

A volatile variable 'x' is used similarly to how it was used in "simple_fiber", as well as having the main context (main_c) initialised by saving the current context with "get_context".

---

Context Switch Condition:

~~~ruby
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

~~~ruby
a message
a message
~~~

---

foo.cpp:

~~~ruby
you called foo
~~~

---

foogoo.cpp:

~~~ruby
you called foo
you called goo
~~~

---
### Task 2

#### Review

---

#### Fiber API

---

#### "Fiber" Class Breakdown

---

#### "Scheduler" Class Breakdown

---

#### Unit testing

---

#### Output


---
### Task 3

#### Review

---

#### Fiber API

---

#### "Fiber" Class Breakdown

---

#### "Scheduler" Class Breakdown

---

#### Unit Testing

---

#### Output