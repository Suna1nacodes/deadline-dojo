#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pole.h"
#include "pid.h"

int main(int argc, char **argv) {
    double tilt = 0.05;           /* default starting lean */

    for (int a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--tilt") == 0 && a + 1 < argc)
            tilt = atof(argv[++a]);
    }

    Pole p;
    pole_init(&p, tilt);

    Pid c;
    pid_init(&c, 60.0, 0.0, 10.0, 200.0);  /* the brain: kp=60, kd=10 */

    double dt = 0.001;            /* each step is 1 millisecond */

    for (int i = 0; i < 2000; i++) {
        double push = pid_update(&c, p.theta, p.omega, dt);
        pole_step(&p, push, dt);

        if (pole_fallen(&p)) {
            printf("The pole fell at t=%.3f s\n", i * dt);
            break;
        }
        if (i % 100 == 0)
            printf("time=%.2f s  lean=%.3f  push=%.1f\n", i * dt, p.theta, push);
    }
    return 0;
}