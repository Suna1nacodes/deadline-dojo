#include "pid.h"

void pid_init(Pid *c, double kp, double ki, double kd, double limit) {
    c->kp = kp;
    c->ki = ki;
    c->kd = kd;
    c->integral = 0.0;
    c->limit = limit;
}

double pid_update(Pid *c, double theta, double omega, double dt) {
    /* I: remember the lean over time, but never let the memory grow forever */
    c->integral += theta * dt;
    if (c->integral >  1.0) c->integral =  1.0;
    if (c->integral < -1.0) c->integral = -1.0;

    /* P: push against the lean, D: slow the tipping, I: fix leftover lean */
    double u = -(c->kp * theta + c->kd * omega + c->ki * c->integral);

    if (u >  c->limit) u =  c->limit;   /* motor can't push forever */
    if (u < -c->limit) u = -c->limit;
    return u;
}