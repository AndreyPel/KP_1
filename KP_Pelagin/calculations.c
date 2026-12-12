#include <math.h>
#include <stddef.h>
#include "calculations.h"

/** Вычисляет Q по значению x и записывает результат в q.
   Возвращает 0 при успехе, -1 при ошибке. */
int compute_q(double x, double* q)
{
    if (q == NULL || !isfinite(x) || x < X_MIN || x > X_MAX)
        return -1;

    if (x < X_BOUND_1)
        *q = 2.0 * (x - 2.0) + 10.0;
    else if (x <= X_BOUND_2)
        *q = (x - 5.0) * (x - 5.0) + 45.0;
    else
        *q = 3.0 * sqrt(x - 7.0) + 55.0;

    return 0;
}

/** Проверяет, находится ли q в диапазоне q0 +/- dq_max.
   Возвращает STATE_NORMAL, STATE_DEVIATION или STATE_ERROR. */
enum State check_state(double q, double q0, double dq_max)
{
    if (!isfinite(q) || !isfinite(q0) || !isfinite(dq_max) || dq_max < 0)
        return STATE_ERROR;

    if (fabs(q - q0) <= dq_max)
        return STATE_NORMAL;
    return STATE_DEVIATION;
}

/** Сравнивает предыдущее q_prev и текущее q значения Q.
   Возвращает SIGNAL_CHANGE, SIGNAL_NONE или SIGNAL_ERROR. */
enum Signal check_signal(double q_prev, double q, double dq_max)
{
    if (!isfinite(q_prev) || !isfinite(q) || !isfinite(dq_max) || dq_max < 0)
        return SIGNAL_ERROR;

    if (fabs(q_prev - q) > dq_max)
        return SIGNAL_CHANGE;
    return SIGNAL_NONE;
}
