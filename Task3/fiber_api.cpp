#include "fiber_api.hpp"
#include "scheduler_class.hpp"
Scheduler s;

void fiber_exit()
{
    s.fiber_exit();
}

void* get_data()
{
    return s.get_data();
}

void yield() {
    s.yield();
}

void spawn(void (*function)(), void *data)
{
    s.spawn(new Fiber(function, data));
}

void do_it()
{
    s.do_it();
}
