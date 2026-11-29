#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "calculations.h"
#include "file_processing.h"

int main(void)
{
    double q0 = Q0, dq_max = DQ_MAX;
    double choice, value;

    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C"); 

    printf("==================================================\n");
    printf("  Мониторинг реактора: концентрация CO2 (вариант 31)\n");
    printf("==================================================\n");
    printf("Диапазон X: %.0f..%.0f %%. Базовое Q0 = %.2f, допуск dQmax = %.2f.\n",
        X_MIN, X_MAX, q0, dq_max);
    printf("Контрольный пример: X = 2.00 %% -> ожидается Q = 54.00.\n");

    while (1)
    {
        printf("\n==================================================\n");
        printf("                   МЕНЮ ПРОГРАММЫ\n");
        printf("==================================================\n");
        printf("1 - Обработать файл измерений\n");
        printf("2 - Изменить настройки параметров контроля\n");
        printf("3 - Выход из программы\n");
        printf("Q0 = %.2f, dQmax = %.2f\n", q0, dq_max);
        printf("==================================================\n");
        printf("Ваш выбор: ");

        if (read_number(&choice) == -1)
            return -1;
        if (choice != 1 && choice != 2 && choice != 3)
        {
            printf("Ошибка ввода: необходимо ввести 1, 2 или 3.\n");
            continue;
        }

        switch ((int)choice)
        {
        case 1:
            if (process_file(DEFAULT_FILE, q0, dq_max) == -1)
                printf("Обработка завершена с ошибками.\n");
            break;
        case 2:
            printf("\n--- Настройки ---\n");
            printf("1 - Изменить Q0 (%.2f)\n", q0);
            printf("2 - Изменить dQmax (%.2f)\n", dq_max);
            printf("3 - Восстановить исходные значения\n");
            printf("0 - Назад\n");
            printf("Ваш выбор: ");

            if (read_number(&choice) == -1)
                return -1;
            if (choice != 0 && choice != 1 && choice != 2 && choice != 3)
            {
                printf("Ошибка ввода. Настройки не изменены.\n");
                break;
            }
            if (choice == 0)
                break;
            if (choice == 3)
            {
                q0 = Q0;
                dq_max = DQ_MAX;
            }
            else
            {
                if (choice == 1)
                    printf("Введите новое Q0: ");
                else
                    printf("Введите новое dQmax: ");

                if (read_number(&value) == -1)
                    return -1;
                if (value < 0)
                {
                    printf("Ошибка ввода. Настройки не изменены.\n");
                    break;
                }
                if (choice == 1)
                    q0 = value;
                else
                    dq_max = value;
            }
            printf("Настройки успешно применены. Q0 = %.2f, dQmax = %.2f.\n", q0, dq_max);
            break;
        case 3:
            printf("\nПрограмма завершена.\n");
            return 0;
        }
    }
}
