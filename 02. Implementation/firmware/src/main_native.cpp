#ifndef PIO_UNIT_TESTING

#include <iostream>
#include "stopwatch.h"

int main() {
    Stopwatch stopwatch;
    stopwatch.toggle(0);
    stopwatch.update(1234);
    stopwatch.toggle(1500);
    std::cout << "StopWatch preview: paused at " << stopwatch.elapsed_ms() << " ms\n";
}

#endif
