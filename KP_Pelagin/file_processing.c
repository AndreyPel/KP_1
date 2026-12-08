#include <stdio.h>
#include <math.h>
#include "file_processing.h"
#include "calculations.h"

int read_value(FILE* f, double* x)
{
    int status;

    status = fscanf(f, "%lf", x);
    if (status == EOF && feof(f) && !ferror(f))
        return 0;
    if (status != 1 || !isfinite(*x))
        return -1;
    return 1;
}

int process_record(double x, double q0, double dq_max, double q_prev,
    int have_prev, double* q, int* state, int* signal)
{
    if (compute_q(x, q) == -1)
        return -1;

    *state = check_state(*q, q0, dq_max);
    *signal = 0;
    if (have_prev)
        *signal = check_signal(q_prev, *q, dq_max);

    if (*state == -1 || *signal == -1)
        return -1;
    return 0;
}

int print_record(int num, double x, double q, int state, int signal)
{
    const char* state_text;
    const char* control_text;

    state_text = state ? "Норма     " : "Отклонение";
    control_text = signal ? "СИГНАЛ: резкое изменение Q!" : "OK";

    if (printf(" %6d | %10.4f | %10.4f | %s | %s\n",
        num, x, q, state_text, control_text) < 0)
        return -1;
    return 0;
}

int process_stream(FILE* f, double q0, double dq_max, int mode)
{
    int total = 0, processed = 0, errors = 0, deviations = 0, signals = 0;
    int status, result = 0, state, signal;
    double x, q, q_prev = 0.0;
    double min_q = 0.0, max_q = 0.0, sum_q = 0.0, sum_q2 = 0.0;
    double mean, variance;

    printf("Q0 = %.2f, dQmax = %.2f\n", q0, dq_max);
    if (mode != MODE_CONTROL)
    {
        printf(" Запись |     X      |     Q      | Состояние  | Контроль\n");
        printf("--------+------------+------------+------------+---------------------------\n");
    }

    while ((status = read_value(f, &x)) != 0)
    {
        total++;
        if (status == -1)
        {
            fprintf(stderr, "Ошибка чтения числа: запись %d.\n", total);
            errors++;
            result = -1;
            break;
        }
        if (x < X_MIN || x > X_MAX)
        {
            fprintf(stderr, "Запись %d: значение %.2f вне диапазона, пропущено.\n", total, x);
            errors++;
            result = -1;
            continue;
        }
        if (process_record(x, q0, dq_max, q_prev, processed != 0,
            &q, &state, &signal) == -1)
        {
            fprintf(stderr, "Ошибка расчёта состояния.\n");
            errors++;
            result = -1;
            break;
        }

        if (mode == MODE_STATISTICS)
        {
            if (processed == 0 || q < min_q)
                min_q = q;
            if (processed == 0 || q > max_q)
                max_q = q;
            sum_q += q;
            sum_q2 += q * q;
        }
        processed++;
        q_prev = q;
        if (state == 0)
            deviations++;
        if (signal == 1)
            signals++;

        if (mode != MODE_CONTROL && print_record(total, x, q, state, signal) == -1)
        {
            fprintf(stderr, "Ошибка вывода записи.\n");
            errors++;
            result = -1;
            break;
        }
    }

    if (total == 0)
    {
        fprintf(stderr, "Поток пуст: записи не найдены.\n");
        return -1;
    }

    printf("\nВсего записей: %d, обработано: %d, ошибок: %d, "
        "отклонений: %d, сигналов: %d.\n",
        total, processed, errors, deviations, signals);

    if (mode == MODE_STATISTICS)
    {
        if (processed == 0)
        {
            fprintf(stderr, "Нет корректных измерений для статистики.\n");
            return -1;
        }
        mean = sum_q / processed;
        variance = sum_q2 / processed - mean * mean;
        if (variance < 0)
            variance = 0;
        printf("\n--- Статистика Q ---\n");
        printf("Минимум: %.4f\nМаксимум: %.4f\nСреднее: %.4f\n", min_q, max_q, mean);
        printf("Дисперсия: %.4f\nСреднее квадратическое отклонение: %.4f\n",
            variance, sqrt(variance));
        printf("Доля отклонений: %.2f %%\n", 100.0 * deviations / processed);
    }
    return result;
}

int process_file(const char* fname, double q0, double dq_max, int mode)
{
    FILE* f;
    int result;

    if ((f = fopen(fname, "r")) == NULL)
    {
        fprintf(stderr, "Ошибка открытия файла для чтения.\n");
        return -1;
    }

    printf("\n--- Обработка файла %s ---\n", fname);
    result = process_stream(f, q0, dq_max, mode);

    if (fclose(f) != 0)
    {
        fprintf(stderr, "Ошибка закрытия файла.\n");
        return -1;
    }
    return result;
}
