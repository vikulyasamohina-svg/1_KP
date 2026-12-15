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

int count_points(double xmin, double xmax,
                 double dx, int interval);

int print_table(Function func, int n,
                double xmin, double dx, int interval);

int print_graph(Function func, int n,
                double xmin, double dx, int interval);

int clear_input();

int main()
{
    int choice, action, interval;
    int n, result;
    double xmin, xmax, dx, x;

    double *values;
    double *arguments;

    Function selected_function;

    setlocale(LC_ALL, "RUS");

    printf("========================================\n");
    printf("       ПРОГРАММА ТАБУЛИРОВАНИЯ\n");
    printf("========================================\n");
    printf("Программа вычисляет функции Y(x) и V(x).\n");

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
            selected_function = func_y;
        else if (choice == 2)
            selected_function = func_v;
        else
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        printf("\nВыберите действие:\n");
        printf("1 - Таблица значений\n");
        printf("2 - Построение графика\n");
        printf("3 - Вычисление в отдельной точке\n");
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

            printf("Результат: %.6f\n",
                   selected_function(x));

            continue;
        }

        if (action != 1 && action != 2)
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        printf("\nВыберите вид промежутка:\n");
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
            printf("Неверный вид промежутка.\n");
            continue;
        }

        printf("\nВведите xmin, xmax и dx: ");
        result = scanf("%lf %lf %lf", &xmin, &xmax, &dx);

        if (result != 3)
        {
            printf("Ошибка ввода.\n");
            clear_input();
            continue;
        }

        if (xmin >= xmax || dx <= 0.0)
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

        // Выделение памяти
        arguments = malloc(n * sizeof(double));
        values = malloc(n * sizeof(double));

        if (arguments == NULL || values == NULL)
        {
            printf("Ошибка выделения памяти.\n");
            free(arguments);
            free(values);
            continue;
        }

        // Вычисление аргументов и значений функции
        int i;
        int k = 0;

        for (i = 0; i < n; i++)
        {
            x = xmin + i * dx;

            if ((interval == 2 || interval == 4) && i == 0)
                continue;

            if ((interval == 2 || interval == 3) &&
                fabs(x - xmax) <= EPS * fmax(1.0, fabs(xmax)))
                continue;

            if (x > xmax + EPS * fmax(1.0, fabs(xmax)))
                continue;

            arguments[k] = x;
            values[k] = selected_function(x);
            k++;
        }

        if (action == 1)
        {
            print_table(selected_function, k, xmin, dx, interval);
        }
        else
        {
            print_graph(selected_function, k, xmin, dx, interval);
        }

        free(arguments);
        free(values);

    } while (1);

    printf("\nРабота программы завершена.\n");

    return 0;
}

// Функция Y(x)
double func_y(double x)
{
    return x * atan(x) - log(sqrt(1.0 + x * x));
}

// Кусочная функция V(x)
double func_v(double x)
{
    if (x <= -1.0)
    {
        return (1.0 + fabs(x)) /
               cbrt(1.0 + x + x * x);
    }
    else if (x < 0.0)
    {
        return 2.0 * log(1.0 + x * x) +
               x * (1.0 + pow(cos(x), 4.0));
    }
    else
    {
        return pow(1.0 + x, 3.0 / 5.0);
    }
}

// Подсчёт количества точек
int count_points(double xmin, double xmax,
                 double dx, int interval)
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

// Таблица значений
int print_table(Function func, int n,
                double xmin, double dx, int interval)
{
    int i;
    double x, y;

    printf("\n====================================\n");
    printf("          ТАБЛИЦА ЗНАЧЕНИЙ\n");
    printf("====================================\n");
    printf("|       x       |       f(x)       |\n");
    printf("------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        x = xmin + i * dx;

        if ((interval == 2 || interval == 4) && i == 0)
            continue;

        y = func(x);

        printf("| %13.6f | %16.6f |\n", x, y);
    }

    printf("------------------------------------\n");

    return 0;
}

// Построение графика
int print_graph(Function func, int n,
                double xmin, double dx, int interval)
{
    double x, y;
    double ymin, ymax;

    int i, col;
    int point_col, axis_col;

    double *values;

    values = malloc(n * sizeof(double));

    if (values == NULL)
        return 1;

    // Первое вычисление значений
    for (i = 0; i < n; i++)
    {
        x = xmin + i * dx;
        values[i] = func(x);
    }

    ymin = values[0];
    ymax = values[0];

    // Поиск минимума и максимума
    for (i = 1; i < n; i++)
    {
        if (values[i] < ymin)
            ymin = values[i];

        if (values[i] > ymax)
            ymax = values[i];
    }

    if (ymin > 0.0 || ymax < 0.0)
        axis_col = -1;
    else if (ymax - ymin < EPS)
        axis_col = GRAPH_WIDTH / 2;
    else
        axis_col = (int)(
            (0.0 - ymin) / (ymax - ymin) *
            (GRAPH_WIDTH - 1) + 0.5
        );

    printf("\n====================================\n");
    printf("             ГРАФИК\n");
    printf("====================================\n");
    printf("Минимум: %f\n", ymin);
    printf("Максимум: %f\n\n", ymax);

    // Построение графика
    for (i = 0; i < n; i++)
    {
        x = xmin + i * dx;
        y = values[i];

        if (ymax - ymin < EPS)
            point_col = GRAPH_WIDTH / 2;
        else
            point_col = (int)(
                (y - ymin) / (ymax - ymin) *
                (GRAPH_WIDTH - 1) + 0.5
            );

        printf("%10.4f : ", x);

        for (col = 0; col < GRAPH_WIDTH; col++)
        {
            if (col == point_col)
                putchar('*');
            else if (col == axis_col)
                putchar('|');
            else
                putchar(' ');
        }

        printf("\n");
    }

    free(values);

    return 0;
}

// Очистка ввода
int clear_input()
{
    int ch;

    while ((ch = getchar()) != '\n')
    {
    }

    return 0;
}