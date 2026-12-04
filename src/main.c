#include <stdio.h>
#include "pole.h"

int main(void) {
    Pole p;
    pole_init(&p, 0.05);      /* start leaning a little bit */
    double dt = 0.001;        /* each step is 1 millisecond */

    for (int i = 0; i < 2000; i++) {
        pole_step(&p, 0.0, dt);   /* we don't push yet */
                if (pole_fallen(&p)) {
            printf("The pole fell at t=%.3f s\n", i * dt);
            break;
        }
        if (i % 100 == 0)
            printf("time=%.2f s  lean=%.3f\n", i * dt, p.theta);
    }
    return 0;
}