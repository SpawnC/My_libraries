#include "delay.h"
#include <time.h>

void delay_ms(unsigned int milliseconds) {
    clock_t start = clock();
    clock_t delay_ticks = (clock_t)((double)milliseconds * CLOCKS_PER_SEC / 1000.0);
    while (clock() - start < delay_ticks) {}
}
