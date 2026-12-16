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

int count_points(double xmin, double xmax, double dx, int interval);

int print_table(Function func, double xmin, double dx,
                int n, int interval);

int print_graph(Function func, double xmin, double dx,
                int n, int interval);

int clear_input();

int main()
{
    int choice, action, interval;
    int n, result;
    double xmin, xmax, dx, x;

    Function func;

    setlocale(LC_ALL, "RUS");

    printf("====================================\n");
    printf("  ПРОГРАММА ТАБУЛИРОВАНИЯ ФУНКЦИЙ\n");
    printf("====================================\n");
    printf("Вариант 26\n");
    printf("Программа предназначена для:\n");
    printf("- вычисления функции Y(x) и V(x);\n");
    printf("- вывода таблицы значений;\n");
    printf("- построения графика;\n");
    printf("- вычисления функции в отдельной точке.\n");
    printf("====================================\n");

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

        // Вычисление функции в отдельной точке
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

        printf("\nКоличество точек: %d\n", n);

        if (action == 1)
            print_table(func, xmin, dx, n, interval);
        else
            print_graph(func, xmin, dx, n, interval);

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

// Вывод таблицы без массивов
int print_table(Function func, double xmin, double dx,
                int n, int interval)
{
    int i, j = 0;
    double x;
    double xmax;
    double eps;

    printf("\n       Таблица значений\n");
    printf("------------------------------------\n");
    printf("|       x       |       f(x)       |\n");
    printf("------------------------------------\n");

    // Вывод значений по количеству точек
    for (i = 0; j < n; i++)
    {
        x = xmin + i * dx;

        if ((interval == 2 || interval == 4) && i == 0)
            continue;

        printf("| %13.6f | %16.6f |\n", x, func(x));
        j++;
    }

    printf("------------------------------------\n");

    return 0;
}

// Построение графика без массивов
// Каждое значение функции вычисляется один раз
int print_graph(Function func, double xmin, double dx,
                int n, int interval)
{
    int i, j, k = 0;
    int point_col, axis_col;
    double x, y;

    axis_col = (int)(
        (0.0 - GRAPH_MIN) /
        (GRAPH_MAX - GRAPH_MIN) *
        (GRAPH_WIDTH - 1) + 0.5
    );

    printf("\nГрафик функции\n");
    printf("Масштаб по вертикальной оси: от %.0f до %.0f\n\n",
           GRAPH_MIN, GRAPH_MAX);

    for (i = 0; k < n; i++)
    {
        x = xmin + i * dx;

        if ((interval == 2 || interval == 4) && i == 0)
            continue;

        // Одно вычисление функции для текущей точки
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

// Очистка ввода
int clear_input()
{
    while (getchar() != '\n')
    {
    }

    return 0;
}
