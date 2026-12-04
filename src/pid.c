#include "pid.h"

void pid_init(Pid *c, double kp, double ki, double kd, double limit) {
    c->kp = kp;
    c->ki = ki;
    c->kd = kd;
    c->integral = 0.0;
    c->limit = limit;
}

double pid_update(Pid *c, double theta, double omega, double dt) {
    (void)omega; (void)dt;                 /* not used yet */
    double u = -(c->kp * theta);           /* push against the lean */
    if (u >  c->limit) u =  c->limit;      /* motor can't push forever */
    if (u < -c->limit) u = -c->limit;
    return u;
}