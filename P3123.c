// Автор: Воропаева Дарья Олеговна, группа бИД-261
//
// Программа выполняет расчёт значений функций Y(x) и V(x) в точке,
// табулирование на промежутке, построение текстового графика,
// сортировку таблицы значений и вставку двух элементов относительно максимума.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define EPS 1e-9
#define END_EPS 1e-6
#define GRAPH_WIDTH 60
#define MAX_POINTS 500
#define TEN_POINTS 10


struct point {
    double x; // значение аргумента
    double y; // значение функции (HUGE_VAL(бесконечность) - вне ОДЗ)
};

// Псевдоним TFunc для указателя на функцию (принимает double, возвращает double)
typedef double (*TFunc)(double);

double calc_y(double x);
double calc_v(double x);
int fill_interval(struct point* parr, TFunc f, double xmin, int first, int n, double dx, int skip_invalid);
void sort_func(struct point* parr, int n, char c);
int insert_at(struct point* parr, int n, struct point before, struct point after);
void print_table(struct point* parr, int n, char* pname);
void print_graph(struct point* parr, int n, char* pname);

// Организует диалог с пользователем, ввод параметров,
// выделение памяти и вызов функций расчёта, сортировки и вставки.
int main() {
    int choice, action, type;      // пункты меню и тип промежутка
    int i, n, count, first, last;  // счётчик, размеры массива и границы индексов
    int res;                       // результат работы функции scanf
    double xmin, xmax, dx, x, y;   // границы промежутка, шаг, аргумент и значение
    char* pname;                   // строковое имя выбранной функции
    TFunc func;                    // указатель на выбранную функцию 
    struct point* pts;             // динамический массив точек таблицы 
    struct point before, after;    // точки для вставки до и после максимума
    char sort_c;                   // направление сортировки ('a' или 'd')

    system("chcp 1251 > nul");
    srand((unsigned)time(NULL));

    printf("Программа: табулирование, график, сортировка и вставка.\n");
    printf("Выполнила: Воропаева Дарья, группа бИД-261.\n");
    printf("Указывать дробные числа через точку, например: 0.5\n");

    while (1) {
        pts = NULL;

        // Выбор исследуемой функции
        printf("\n1 - Y(x) = ln(x^2) - x + 4\n");
        printf("2 - V(x) = { |x|,    если |x| > 1;\n");
        printf("           { 1 + x,  если x <= -1;\n");
        printf("           { sin(x), иначе (-1 < x <= 1)\n");
        printf("0 - выход\nВаш выбор: ");
        res = scanf("%d", &choice);
        if (res != 1 || choice == 0)
            break;
        if (choice != 1 && choice != 2) {
            printf("Неверный выбор.\n");
            continue;
        }

        // Назначаем указатель на функцию и её имя
        if (choice == 1) {
            func = calc_y;
            pname = "Y(x)";
        }
        else {
            func = calc_v;
            pname = "V(x)";
        }

        // Выбор режима работы программы
        printf("\n1 - значение в точке\n");
        printf("2 - таблица значений\n");
        printf("3 - график функции\n");
        printf("4 - набор введённых аргументов\n");
        printf("5 - десять значений\n");
        printf("6 - N случайных аргументов\n");
        printf("7 - сортировка таблицы\n");
        printf("8 - вставка двух элементов около максимума\n");
        printf("Ваш выбор: ");
        res = scanf("%d", &action);
        if (res != 1)
            break;

        // Режим 1: вычисление в одной точке (массив не нужен)
        if (action == 1) {
            printf("Введите x: ");
            res = scanf("%lf", &x);
            if (res != 1)
                break;
            y = func(x);
            if (!isfinite(y))
                printf("Не определена при x = %g\n", x);
            else
                printf("%s = %.6f\n", pname, y);
            continue;
        }

        // 1. Ввод границ и расчёт размера массива n перед выделением памяти
        if (action == 2 || action == 3 || action == 7 || action == 8) {
            printf("Тип промежутка (1: [a;b], 2: (a;b), 3: [a;b), 4: (a;b]): ");
            res = scanf("%d", &type);
            if (res != 1 || type < 1 || type > 4) {
                printf("Ошибка типа промежутка.\n");
                continue;
            }
            printf("Введите xmin, xmax и dx: ");
            res = scanf("%lf %lf %lf", &xmin, &xmax, &dx);
            if (res != 3 || dx <= 0.0 || xmin > xmax || (xmin == xmax && type != 1)) {
                printf("Ошибка границ или шага.\n");
                continue;
            }
            count = (int)floor((xmax - xmin) / dx + EPS) + 1;
            first = (type == 2 || type == 4) ? 1 : 0;
            last = count - 1;
            if ((type == 2 || type == 3) && fabs(xmin + last * dx - xmax) < END_EPS)
                last--;
            n = last - first + 1;
            if (n <= 0) {
                printf("Нет точек на промежутке.\n");
                continue;
            }
        }
        else if (action == 4 || action == 6) {
            printf("Сколько точек (1..%d)? ", MAX_POINTS);
            res = scanf("%d", &n);
            if (res != 1 || n <= 0)
                break;
        }
        else if (action == 5) {
            n = TEN_POINTS;
        }
        else {
            printf("Нет такого пункта.\n");
            continue;
        }

        if ((action == 8 && n > MAX_POINTS - 2) || (action != 8 && n > MAX_POINTS)) {
            printf("Ошибка: слишком много точек.\n");
            continue;
        }

        // 2. Однократное выделение динамической памяти
        pts = (struct point*)malloc((n + 2) * sizeof(struct point));
        if (!pts)
            break;

        // 3. Обработка режимов через передачу массива в функции 
        switch (action) {
        case 2: // таблица значений
            fill_interval(pts, func, xmin, first, n, dx, 0);
            print_table(pts, n, pname);
            break;

        case 3: // график функции
            fill_interval(pts, func, xmin, first, n, dx, 0);
            print_graph(pts, n, pname);
            break;

        case 4: // набор введённых аргументов
            for (i = 0; i < n; i++) {
                printf("x[%d] = ", i + 1);
                res = scanf("%lf", &pts[i].x);
                if (res != 1)
                    break;
                pts[i].y = func(pts[i].x);
            }
            if (i == n)
                print_table(pts, n, pname);
            break;

        case 5: // десять значений
            printf("Введите xmin и dx: ");
            res = scanf("%lf %lf", &xmin, &dx);
            if (res == 2 && dx > 0.0) {
                fill_interval(pts, func, xmin, 0, n, dx, 0);
                print_table(pts, n, pname);
            }
            break;

        case 6: // N случайных аргументов
            printf("Введите xmin и xmax: ");
            res = scanf("%lf %lf", &xmin, &xmax);
            if (res == 2 && xmin < xmax) {
                for (i = 0; i < n; i++) {
                    pts[i].x = xmin + (xmax - xmin) * ((double)rand() / RAND_MAX);
                    pts[i].y = func(pts[i].x);
                }
                print_table(pts, n, pname);
            }
            break;

        case 7: // сортировка таблицы
            printf("Сортировка (a - по возрастанию, d - по убыванию): ");
            res = scanf(" %c", &sort_c);
            if (res != 1 || (sort_c != 'a' && sort_c != 'A' && sort_c != 'd' && sort_c != 'D')) {
                printf("Ошибка: введите 'a' или 'd'.\n");
                break;
            }
            count = fill_interval(pts, func, xmin, first, n, dx, 1);
            sort_func(pts, count, sort_c);
            print_table(pts, count, pname);
            break;

        case 8: // вставка двух элементов около максимума
            count = fill_interval(pts, func, xmin, first, n, dx, 1);
            printf("Введите x (после максимума): ");
            if (scanf("%lf", &after.x) != 1)
                break;
            after.y = func(after.x);

            printf("Введите x (перед максимумом): ");
            if (scanf("%lf", &before.x) != 1)
                break;
            before.y = func(before.x);

            count = insert_at(pts, count, before, after);
            print_table(pts, count, pname);
            break;
        }

        // 4. Однократное освобождение памяти
        free(pts);
    }

    return 0;
}

// Заполняет массив точками на промежутке
// skip_invalid = 1 пропускает точки вне ОДЗ, 0 - записывает все.
int fill_interval(struct point* parr, TFunc f, double xmin, int first, int n, double dx, int skip_invalid) {
    int i, count = 0;
    double x, y;
    for (i = 0; i < n; i++) {
        x = xmin + (first + i) * dx;
        y = f(x);
        if (!skip_invalid || isfinite(y)) {
            parr[count].x = x;
            parr[count].y = y;
            count++;
        }
    }
    return count;
}

// Вычисляет значение функции Y(x) = ln(x^2) - x + 4 с проверкой ОДЗ.
double calc_y(double x) {
    if (fabs(x) <= EPS)
        return HUGE_VAL;
    return log(x * x) - x + 4.0;
}

// Вычисляет значение кусочной функции V(x).
double calc_v(double x) {
    if (x <= -1.0)
        return 1.0 + x;
    if (x > 1.0 + EPS)
        return fabs(x);
    return sin(x);
}

// Сортирует массив точек методом пузырька по полю y.
void sort_func(struct point* parr, int n, char c) {
    int i, j;
    struct point tmp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (((c == 'a' || c == 'A') && parr[j].y > parr[j + 1].y) ||
                ((c == 'd' || c == 'D') && parr[j].y < parr[j + 1].y)) {
                tmp = parr[j];
                parr[j] = parr[j + 1];
                parr[j + 1] = tmp;
            }
        }
    }
}

// Находит максимальный элемент по y и вставляет after после него, а before перед ним (Лаб. 16).
int insert_at(struct point* parr, int n, struct point before, struct point after) {
    int i, idx_max = 0;
    if (n <= 0)
        return n;
    for (i = 1; i < n; i++) {
        if (parr[i].y > parr[idx_max].y)
            idx_max = i;
    }
    for (i = n; i > idx_max + 1; i--)
        parr[i] = parr[i - 1];
    parr[idx_max + 1] = after;
    n++;
    for (i = n; i > idx_max; i--)
        parr[i] = parr[i - 1];
    parr[idx_max] = before;
    n++;
    return n;
}
// Выводит таблицу значений аргумента и функции в консоль.
void print_table(struct point* parr, int n, char* pname) {
    int i;
    printf(".------------.-----------------.\n");
    printf("|     %-6s |      %-10s |\n", "x", pname);
    printf(".------------.-----------------.\n");
    for (i = 0; i < n; i++) {
        if (!isfinite(parr[i].y))
            printf("| %10.4f | %15s |\n", parr[i].x, "не определена");
        else
            printf("| %10.4f | %15.6f |\n", parr[i].x, parr[i].y);
    }
    printf(".------------.-----------------.\n");
}
// Строит текстовый график функции символами звёздочки с осью при y = 0.
void print_graph(struct point* parr, int n, char* pname) {
    int i, col, axis_col = -1, point_col, has_val = 0;
    double ymin = 0.0, ymax = 0.0, yr;
    for (i = 0; i < n; i++) {
        if (isfinite(parr[i].y)) {
            if (!has_val || parr[i].y < ymin)
                ymin = parr[i].y;
            if (!has_val || parr[i].y > ymax)
                ymax = parr[i].y;
            has_val = 1;
        }
    }
    if (!has_val) {
        printf("Нет точек для графика.\n");
        return;
    }
    yr = ymax - ymin;
    if (ymin <= 0.0 && ymax >= 0.0 && yr > EPS)
        axis_col = (int)(-ymin / yr * (GRAPH_WIDTH - 1) + 0.5);
    printf("\nГрафик %s (y от %.4f до %.4f)\n", pname, ymin, ymax);
    for (i = 0; i < n; i++) {
        point_col = -1;
        if (isfinite(parr[i].y)) {
            point_col = (yr < EPS) ? GRAPH_WIDTH / 2
                : (int)((parr[i].y - ymin) / yr * (GRAPH_WIDTH - 1) + 0.5);
        }
        printf("%10.4f :", parr[i].x);
        for (col = 0; col < GRAPH_WIDTH; col++) {
            if (col == point_col)
                putchar('*');
            else if (col == axis_col)
                putchar('|');
            else
                putchar(' ');
        }
        putchar('\n');
    }
}
