#pragma once

#include "context/context.hpp"
#include <cstdint>
#include <iostream>


class Fiber {
public:
    // Constructor that takes a function pointer (fiber function)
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

    // Destructor to clean up allocated resources
    ~Fiber() {
        delete[] stack;
    }

    // Function to switch to this fiber
    void switchTo() {
        set_context(&context);
    }

    // Function to yield control for other fibers to run
    void yield(Fiber* f) {
        swap_context(&context, &f->context);
    }

    // Function to retrieve data
    void* get_data() {
        return data;
    }

private:
    Context context;
    char* stack;
    char* stackPointer;
    void* data;
};
