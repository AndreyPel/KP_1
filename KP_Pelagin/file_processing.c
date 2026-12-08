#define _CRT_SECURE_NO_WARNINGS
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

int print_record(int num, double x, double q, int state, int signal)
{
    const char* state_text;
    const char* control_text;

    state_text = state ? "Норма     " : "Отклонение";
    control_text = signal ? "СИГНАЛ: резкое изменение Q!" : "OK";

    if (printf(" %6d | %10.4f | %10.4f | %s | %s\n",
        num, x, q, state_text, control_text) < 0)
    {
        fprintf(stderr, "Ошибка вывода записи.\n");
        return -1;
    }

    return 0;
}

int process_stream(FILE* f, double q0, double dq_max)
{
    int total = 0, processed = 0, errors = 0, deviations = 0, signals = 0;
    int have_prev = 0, status, result = 0, state, signal;
    double x, q, q_prev = 0.0;

    printf("Q0 = %.2f, dQmax = %.2f\n", q0, dq_max);
    printf(" Запись |     X      |     Q      | Состояние  | Контроль\n");
    printf("--------+------------+------------+------------+---------------------------\n");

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

        if (compute_q(x, &q) == -1)
        {
            fprintf(stderr, "Запись %d: значение %.2f вне диапазона, пропущено.\n", total, x);
            errors++;
            result = -1;
            continue;
        }

        state = check_state(q, q0, dq_max);
        signal = have_prev ? check_signal(q_prev, q, dq_max) : 0;
        if (state == -1 || signal == -1)
        {
            fprintf(stderr, "Ошибка расчёта состояния.\n");
            errors++;
            result = -1;
            break;
        }

        processed++;
        have_prev = 1;
        q_prev = q;
        if (state == 0)
            deviations++;
        if (signal == 1)
            signals++;

        if (print_record(total, x, q, state, signal) == -1)
        {
            errors++;
            result = -1;
            break;
        }
    }

    if (total == 0 && result == 0)
    {
        fprintf(stderr, "Поток пуст: записи не найдены.\n");
        return -1;
    }

    printf("\nВсего записей: %d, обработано: %d, ошибок: %d, "
        "отклонений: %d, сигналов: %d.\n",
        total, processed, errors, deviations, signals);

    return result;
}

int process_file(const char* fname, double q0, double dq_max)
{
    FILE* f;
    int result;

    if ((f = fopen(fname, "r")) == NULL)
    {
        fprintf(stderr, "Ошибка открытия файла для чтения.\n");
        return -1;
    }

    printf("\n--- Обработка файла %s ---\n", fname);
    result = process_stream(f, q0, dq_max);

    if (fclose(f) != 0)
    {
        fprintf(stderr, "Ошибка закрытия файла.\n");
        return -1;
    }

    return result;
}
