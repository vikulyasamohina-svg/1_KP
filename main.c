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

#define EPS 1e-9
#define GRAPH_WIDTH 60
#define GRAPH_MIN -10.0
#define GRAPH_MAX 10.0

// Указатель на функцию
typedef double (*Function)(double);

// Прототипы функций
double func_y(double x);
double func_v(double x);

int point_allowed(double x, double xmin, double xmax,
                  int i, int interval);

int count_points(double xmin, double xmax,
                 double dx, int interval);

int print_table(Function func, double xmin, double xmax,
                double dx, int n, int interval);

int print_graph(Function func, double xmin, double xmax,
                double dx, int n, int interval);

int main()
{
    int choice, action, interval;
    int n;
    double xmin, xmax, dx, x;

    Function func;

    setlocale(LC_ALL, "RUS");

    printf("========================================\n");
    printf("     ПРОГРАММА ТАБУЛИРОВАНИЯ ФУНКЦИЙ\n");
    printf("========================================\n");
    printf("Вариант 26\n\n");
    printf("Программа предназначена для:\n");
    printf("- вычисления функций Y(x) и V(x);\n");
    printf("- построения таблицы значений;\n");
    printf("- построения графика функции;\n");
    printf("- вычисления функции в отдельной точке.\n");
    printf("========================================\n");

    do
    {
        printf("\nВыберите функцию:\n");
        printf("1 - Y(x)\n");
        printf("2 - V(x)\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 0:
                break;

            case 1:
                func = func_y;
                break;

            case 2:
                func = func_v;
                break;

            default:
                printf("Неверный выбор.\n");
                continue;
        }

        if (choice == 0)
            break;

        printf("\nВыберите действие:\n");
        printf("1 - Таблица значений\n");
        printf("2 - График\n");
        printf("3 - Вычисление в отдельной точке\n");
        printf("Ваш выбор: ");

        scanf("%d", &action);

        switch (action)
        {
            case 1:
            case 2:
                break;

            case 3:
                printf("Введите x: ");
                scanf("%lf", &x);

                printf("Результат: %.6f\n", func(x));
                continue;

            default:
                printf("Неверный выбор.\n");
                continue;
        }

        printf("\nВыберите вид промежутка:\n");
        printf("1 - [xmin; xmax]\n");
        printf("2 - (xmin; xmax)\n");
        printf("3 - [xmin; xmax)\n");
        printf("4 - (xmin; xmax]\n");
        printf("Ваш выбор: ");

        scanf("%d", &interval);

        switch (interval)
        {
            case 1:
            case 2:
            case 3:
            case 4:
                break;

            default:
                printf("Неверный выбор.\n");
                continue;
        }

        printf("\nВведите xmin, xmax и dx: ");
        scanf("%lf %lf %lf", &xmin, &xmax, &dx);

        if (xmin >= xmax || dx <= 0)
        {
            printf("Неверные границы или шаг.\n");
            continue;
        }

        // Подсчёт количества точек
        n = count_points(xmin, xmax, dx, interval);

        if (n <= 0)
        {
            printf("Нет точек для вычисления.\n");
            continue;
        }

        printf("\nКоличество точек: %d\n", n);

        // Вывод таблицы или графика
        if (action == 1)
            print_table(func, xmin, xmax, dx, n, interval);
        else
            print_graph(func, xmin, xmax, dx, n, interval);

    } while (1);

    printf("\nПрограмма завершена.\n");

    return 0;
}

// Функция Y(x)
double func_y(double x)
{
    return x * atan(x) - log(sqrt(1 + x * x));
}

// Кусочная функция V(x)
double func_v(double x)
{
    if (x <= -1)
        return (1 + fabs(x)) / cbrt(1 + x + x * x);

    else if (x < 0)
        return 2 * log(1 + x * x) +
               x * (1 + pow(cos(x), 4));

    else
        return pow(1 + x, 3.0 / 5.0);
}

// Проверка принадлежности точки промежутку
int point_allowed(double x, double xmin, double xmax,
                  int i, int interval)
{
    double eps = EPS * fmax(1.0,
                            fmax(fabs(xmin), fabs(xmax)));

    if (x > xmax + eps)
        return 0;

    // Исключение левой границы
    if ((interval == 2 || interval == 4) && i == 0)
        return 0;

    // Исключение правой границы
    if ((interval == 2 || interval == 3) &&
        fabs(x - xmax) <= eps)
        return 0;

    return 1;
}

// Подсчёт количества точек
int count_points(double xmin, double xmax,
                 double dx, int interval)
{
    int i, n = 0;
    double x;

    for (i = 0; ; i++)
    {
        x = xmin + i * dx;

        if (x > xmax + EPS *
            fmax(1.0, fmax(fabs(xmin), fabs(xmax))))
            break;

        if (point_allowed(x, xmin, xmax, i, interval))
            n++;
    }

    return n;
}

// Вывод таблицы значений
int print_table(Function func, double xmin, double xmax,
                double dx, int n, int interval)
{
    int i, j = 0;
    double x, y;
    double eps = EPS * fmax(1.0,
                            fmax(fabs(xmin), fabs(xmax)));

    printf("\n          ТАБЛИЦА ЗНАЧЕНИЙ\n");
    printf("--------------------------------------\n");
    printf("|       x       |       f(x)         |\n");
    printf("--------------------------------------\n");

    for (i = 0; j < n; i++)
    {
        x = xmin + i * dx;

        if (!point_allowed(x, xmin, xmax, i, interval))
            continue;

        // Уточнение значения правой границы
        if (fabs(x - xmax) <= eps)
            x = xmax;

        y = func(x);

        printf("| %13.6f | %18.6f |\n", x, y);

        j++;
    }

    printf("--------------------------------------\n");

    return 0;
}

// Построение графика
int print_graph(Function func, double xmin, double xmax,
                double dx, int n, int interval)
{
    int i, j, k = 0;
    int point_col, axis_col;
    double x, y;
    double eps = EPS * fmax(1.0,
                            fmax(fabs(xmin), fabs(xmax)));

    axis_col = (int)(
        (0.0 - GRAPH_MIN) /
        (GRAPH_MAX - GRAPH_MIN) *
        (GRAPH_WIDTH - 1) + 0.5
    );

    printf("\n             ГРАФИК ФУНКЦИИ\n");
    printf("Вертикальный масштаб: от %.0f до %.0f\n\n",
           GRAPH_MIN, GRAPH_MAX);

    for (i = 0; k < n; i++)
    {
        x = xmin + i * dx;

        if (!point_allowed(x, xmin, xmax, i, interval))
            continue;

        if (fabs(x - xmax) <= eps)
            x = xmax;

        // Функция вычисляется один раз для каждой точки
        y = func(x);

        point_col = (int)(
            (y - GRAPH_MIN) /
            (GRAPH_MAX - GRAPH_MIN) *
            (GRAPH_WIDTH - 1) + 0.5
        );

        if (point_col < 0)
            point_col = 0;

        if (point_col >= GRAPH_WIDTH)
            point_col = GRAPH_WIDTH - 1;

        printf("%10.4f : ", x);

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

        k++;
    }

    return 0;
}
