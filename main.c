/*
* Курсовой проект «Разработка программы табулирования функции»
 * Подзадача 1. Вариант 26 (Самохина В.Е., 6ИД-261)
 *
 * Y(x) = x * arctg(x) - ln(sqrt(1 + x^2))
 *
 *        | (1 + |x|) / cbrt(1 + x + x^2),             x <= -1
 * V(x) = | 2 * ln(1 + x^2) + x * (1 + cos^4(x)),      -1 < x < 0
 *        | (1 + x)^(3/5),                             x >= 0
 */

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>

#define EPS 1e-9
#define GRAPH_WIDTH 60

// Указатель на функцию
typedef double (*Function)(double);

// Прототипы функций
double func_y(double x);
double func_v(double x);

int count_points(double xmin, double xmax, double dx, int interval);
int print_table(double x[], double y[], int n);
int print_graph(double x[], double y[], int n);
int clear_input();

int main()
{
    int choice, action, interval;
    int n, i, result;
    double xmin, xmax, dx, x;

    double *x_values, *y_values;
    Function func;

    setlocale(LC_ALL, "RUS");

    printf("Программа табулирования функций\n");
    printf("Вариант 26\n");

    do
    {
        printf("\nВыберите функцию:\n");
        printf("1 - Y(x)\n");
        printf("2 - V(x)\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        result = scanf("%d", &choice);

        if (result != 1)
        {
            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        if (choice == 0)
            break;

        if (choice == 1)
            func = func_y;
        else if (choice == 2)
            func = func_v;
        else
        {
            printf("Неверный выбор.\n");
            continue;
        }

        printf("\nВыберите действие:\n");
        printf("1 - Таблица\n");
        printf("2 - График\n");
        printf("3 - Вычисление в точке\n");
        printf("Ваш выбор: ");

        result = scanf("%d", &action);

        if (result != 1)
        {
            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        // Вычисление в отдельной точке
        if (action == 3)
        {
            printf("Введите x: ");

            result = scanf("%lf", &x);

            if (result != 1)
            {
                printf("Ошибка ввода.\n");
                clear_input();
                continue;
            }

            printf("Результат: %.6f\n", func(x));
            continue;
        }

        if (action != 1 && action != 2)
        {
            printf("Неверный выбор.\n");
            continue;
        }

        printf("\nВыберите промежуток:\n");
        printf("1 - [xmin; xmax]\n");
        printf("2 - (xmin; xmax)\n");
        printf("3 - [xmin; xmax)\n");
        printf("4 - (xmin; xmax]\n");
        printf("Ваш выбор: ");

        result = scanf("%d", &interval);

        if (result != 1)
        {
            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        if (interval < 1 || interval > 4)
        {
            printf("Неверный выбор.\n");
            continue;
        }

        printf("Введите xmin, xmax и dx: ");

        result = scanf("%lf %lf %lf", &xmin, &xmax, &dx);

        if (result != 3)
        {
            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        if (xmin >= xmax || dx <= 0)
        {
            printf("Неверные границы или шаг.\n");
            continue;
        }

        n = count_points(xmin, xmax, dx, interval);

        if (n <= 0)
        {
            printf("Нет точек для вычисления.\n");
            continue;
        }

        // Создание массивов
        x_values = malloc(n * sizeof(double));
        y_values = malloc(n * sizeof(double));

        if (x_values == NULL || y_values == NULL)
        {
            printf("Ошибка выделения памяти.\n");
            free(x_values);
            free(y_values);
            continue;
        }

        // Вычисление значений функции
        i = 0;

        for (int j = 0; ; j++)
        {
            x = xmin + j * dx;

            if (x > xmax + EPS * fmax(1.0, fabs(xmax)))
                break;

            if ((interval == 2 || interval == 4) && j == 0)
                continue;

            if ((interval == 2 || interval == 3) &&
                fabs(x - xmax) <= EPS * fmax(1.0, fabs(xmax)))
                continue;

            x_values[i] = x;
            y_values[i] = func(x);
            i++;
        }

        if (action == 1)
            print_table(x_values, y_values, n);
        else
            print_graph(x_values, y_values, n);

        free(x_values);
        free(y_values);

    } while (1);

    printf("\nПрограмма завершена.\n");

    return 0;
}

// Функция Y(x)
double func_y(double x)
{
    return x * atan(x) - log(sqrt(1 + x * x));
}

// Функция V(x)
double func_v(double x)
{
    if (x <= -1)
        return (1 + fabs(x)) / cbrt(1 + x + x * x);

    if (x < 0)
        return 2 * log(1 + x * x) +
               x * (1 + pow(cos(x), 4));

    return pow(1 + x, 3.0 / 5.0);
}

// Подсчёт количества точек
int count_points(double xmin, double xmax, double dx, int interval)
{
    int i, n = 0;
    double x;
    double eps = EPS * fmax(1.0, fabs(xmax));

    for (i = 0; ; i++)
    {
        x = xmin + i * dx;

        if (x > xmax + eps)
            break;

        if ((interval == 2 || interval == 4) && i == 0)
            continue;

        if ((interval == 2 || interval == 3) &&
            fabs(x - xmax) <= eps)
            continue;

        n++;
    }

    return n;
}

// Вывод таблицы
int print_table(double x[], double y[], int n)
{
    int i;

    printf("\n       Таблица значений\n");
    printf("------------------------------------\n");
    printf("|       x       |       f(x)       |\n");
    printf("------------------------------------\n");

    for (i = 0; i < n; i++)
        printf("| %13.6f | %16.6f |\n", x[i], y[i]);

    printf("------------------------------------\n");

    return 0;
}

// Построение графика
int print_graph(double x[], double y[], int n)
{
    int i, j;
    int point_col, axis_col;

    double ymin = y[0];
    double ymax = y[0];

    // Поиск минимального и максимального значения
    for (i = 1; i < n; i++)
    {
        if (y[i] < ymin)
            ymin = y[i];

        if (y[i] > ymax)
            ymax = y[i];
    }

    if (ymin > 0 || ymax < 0)
        axis_col = -1;
    else if (ymax - ymin < EPS)
        axis_col = GRAPH_WIDTH / 2;
    else
        axis_col = (int)(
            (0 - ymin) / (ymax - ymin) *
            (GRAPH_WIDTH - 1) + 0.5
        );

    printf("\nГрафик функции\n");
    printf("Минимум: %f\n", ymin);
    printf("Максимум: %f\n\n", ymax);

    // Построение графика по готовым значениям
    for (i = 0; i < n; i++)
    {
        if (ymax - ymin < EPS)
            point_col = GRAPH_WIDTH / 2;
        else
            point_col = (int)(
                (y[i] - ymin) / (ymax - ymin) *
                (GRAPH_WIDTH - 1) + 0.5
            );

        printf("%10.4f : ", x[i]);

        for (j = 0; j < GRAPH_WIDTH; j++)
        {
            if (j == point_col)
                printf("*");
            else if (j == axis_col)
                printf("|");
            else
                printf(" ");
        }

        printf("\n");
    }

    return 0;
}

// Очистка ввода
int clear_input()
{
    while (getchar() != '\n')
    {
    }

    return 0;
}
