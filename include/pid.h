#ifndef PID_H
#define PID_H

typedef struct {
    double kp, ki, kd;   /* how strong each part of the brain is */
    double integral;     /* a running total (used later) */
    double limit;        /* biggest push the motor can give */
} Pid;

void pid_init(Pid *c, double kp, double ki, double kd, double limit);
double pid_update(Pid *c, double theta, double omega, double dt);

#endif