#include <math.h>
#include "pole.h"

#define GRAVITY  9.81
#define POLE_LEN 0.5

void pole_init(Pole *p, double start_tilt) {
    p->theta = start_tilt;
    p->omega = 0.0;
}

void pole_step(Pole *p, double push, double dt) {
    /* gravity tips the pole over, our push fights back */
    double accel = (GRAVITY / POLE_LEN) * sin(p->theta) + push;
    p->omega += accel * dt;
    p->theta += p->omega * dt;
}
int pole_fallen(const Pole *p) {
    return fabs(p->theta) > 1.0;   /* leaning more than about 57 degrees */
}