#include "pid.h"

void pid_init(Pid *c, double kp, double ki, double kd, double limit) {
    c->kp = kp;
    c->ki = ki;
    c->kd = kd;
    c->integral = 0.0;
    c->limit = limit;
}

double pid_update(Pid *c, double theta, double omega, double dt) {
    (void)dt;                                       /* used later for the I part */
    double u = -(c->kp * theta + c->kd * omega);    /* P: push against the lean, D: slow the tipping */
    if (u >  c->limit) u =  c->limit;               /* motor can't push forever */
    if (u < -c->limit) u = -c->limit;
    return u;
}