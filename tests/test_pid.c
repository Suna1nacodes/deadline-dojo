#include <stdio.h>
#include <math.h>
#include "pole.h"
#include "pid.h"

int main(void) {
    Pole p;
    Pid c;
    pole_init(&p, 0.2);                       /* a big starting lean */
    pid_init(&c, 60.0, 0.0, 10.0, 200.0);

    for (int i = 0; i < 3000; i++) {          /* 3 seconds */
        double push = pid_update(&c, p.theta, p.omega, 0.001);
        pole_step(&p, push, 0.001);
        if (pole_fallen(&p)) {
            printf("FAIL: pole fell at step %d\n", i);
            return 1;
        }
    }

    if (fabs(p.theta) < 0.001) {
        printf("PASS: controller catches the pole\n");
        return 0;
    }
    printf("FAIL: pole did not settle (lean=%.4f)\n", p.theta);
    return 1;
}