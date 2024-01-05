#pragma once

#include "context/context.hpp"
#include "fiber_class.hpp"
#include <deque>

class Scheduler {
public:
    // Spawn a new fiber
    void spawn(Fiber* f) {
        fibers.push_back(f);
    }

    void do_it() {
        // return here to re-enter scheduler
        get_context(&context);

        if (!fibers.empty()) {
            current_fiber = fibers.front();
            fibers.pop_front();

            // jump to task
            current_fiber->switchTo();
        }
    }

    void yield() {
        if (!fibers.empty()) {
            Fiber* f = fibers.front();
            fibers.pop_front();
            fibers.push_back(current_fiber);
            current_fiber = f;
            fibers.front()-> yield(current_fiber);
        }
    }

    void* get_data() {
        return (current_fiber -> get_data());
    }

    // terminates a fiber
    void fiber_exit() {
        // jump back to the scheduler 'loop'
        set_context(&context);
    }

private:
    std::deque<Fiber*> fibers;
    Context context;
    Fiber* current_fiber;
};