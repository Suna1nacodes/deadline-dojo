int pole_fallen(const Pole *p);
#ifndef POLE_H
#define POLE_H

typedef struct {
    double theta;   /* how much the pole leans. 0 means straight up */
    double omega;   /* how fast it is tipping over */
} Pole;

void pole_init(Pole *p, double start_tilt);
void pole_step(Pole *p, double push, double dt);

#endif