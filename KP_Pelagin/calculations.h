#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define X_MIN      0.0
#define X_MAX      20.0
#define X_BOUND_1  2.0
#define X_BOUND_2  8.0
#define Q0         45.0
#define DQ_MAX     11.0

/** Результат проверки состояния процесса. */
enum State
{
    STATE_ERROR = -1,
    STATE_DEVIATION = 0,
    STATE_NORMAL = 1
};

/** Результат проверки резкого изменения Q. */
enum Signal
{
    SIGNAL_ERROR = -1,
    SIGNAL_NONE = 0,
    SIGNAL_CHANGE = 1
};

/** Расчёт Q по X: 0 — успех, -1 — ошибка. */
int compute_q(double x, double* q);
/** Проверяет состояние и возвращает значение enum State. */
enum State check_state(double q, double q0, double dq_max);
/** Проверяет резкое изменение Q и возвращает значение enum Signal. */
enum Signal check_signal(double q_prev, double q, double dq_max);

#endif
