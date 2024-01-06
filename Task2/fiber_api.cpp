#include "fiber_api.hpp"
#include "scheduler_class.hpp"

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
