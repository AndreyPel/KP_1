#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define X_MIN      0.0
#define X_MAX      20.0
#define X_BOUND_1  2.0
#define X_BOUND_2  8.0
#define Q0         45.0
#define DQ_MAX     11.0

int compute_q(double x, double* q);
int check_state(double q, double q0, double dq_max);
int check_signal(double q_prev, double q, double dq_max);

#endif
