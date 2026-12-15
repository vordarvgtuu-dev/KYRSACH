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

typedef struct {
    double x; // значение аргумента
    double y; // значение функции (HUGE_VAL - вне ОДЗ)
} point_t;

double func_y(double x);
double func_v(double x);
double calc_func(int choice, double x);
void sort_func(point_t* parr, int n, char c);
int insert_at(point_t* parr, int n, point_t before, point_t after);
void print_table(point_t* parr, int n, char* pname);
void print_graph(point_t* parr, int n, char* pname);

// Организует диалог с пользователем, ввод параметров,
// выделение памяти и вызов функций расчёта, сортировки и вставки.
// Возвращает 0 при штатном завершении работы программы.
int main() {
    int choice, action, type;      // пункты меню и тип промежутка
    int i, n, count, first, last;  // счётчик, размеры массива и границы индексов
    int res;                       // результат работы функции scanf
    double xmin, xmax, dx, x, y;   // границы промежутка, шаг, аргумент и значение
    char* pname;                   // строковое имя выбранной функции
    point_t* pts;                  // динамический массив точек таблицы
    point_t before, after;         // точки для вставки до и после максимума
    char sort_c;                   // направление сортировки ('a' или 'd')

    system("chcp 1251 > nul");
    srand((unsigned)time(NULL));

    printf("Программа: табулирование, график, сортировка и вставка.\n");
    printf("Выполнила: Воропаева Дарья, группа бИД-261.\n");
    printf("Указывать дробные числа через точку, например: 0.5\n");

    while (1) {
        pts = NULL; // обнуление указателя перед новым проходом цикла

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

        pname = (choice == 1) ? "Y(x)" : "V(x)";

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

        // Ввод границ промежутка и расчёт количества точек с учётом типа скобок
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

            // Сначала исключаем выколотые границы, затем проверяем лимит MAX_POINTS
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
            if ((action == 8 && n > MAX_POINTS - 2) ||
                (action != 8 && n > MAX_POINTS)) {
                printf("Ошибка: слишком много точек.\n");
                continue;
            }
        }

        switch (action) {
        case 1: // расчёт значения функции в одной заданной точке
            printf("Введите x: ");
            res = scanf("%lf", &x);
            if (res != 1)
                break;
            y = calc_func(choice, x);
            if (!isfinite(y))
                printf("Не определена при x = %g\n", x);
            else
                printf("%s = %.6f\n", pname, y);
            break;

        case 2:
        case 3: // построение таблицы значений или текстового графика
            pts = (point_t*)malloc(n * sizeof(point_t));
            if (!pts)
                break;
            for (i = 0; i < n; i++) {
                pts[i].x = xmin + (first + i) * dx;
                pts[i].y = calc_func(choice, pts[i].x);
            }
            if (action == 2)
                print_table(pts, n, pname);
            else
                print_graph(pts, n, pname);
            break;

        case 4: // расчёт значений для произвольного набора аргументов
            printf("Сколько точек (1..%d)? ", MAX_POINTS);
            res = scanf("%d", &n);
            if (res != 1 || n <= 0 || n > MAX_POINTS)
                break;
            pts = (point_t*)malloc(n * sizeof(point_t));
            if (!pts)
                break;
            for (i = 0; i < n; i++) {
                printf("x[%d] = ", i + 1);
                res = scanf("%lf", &pts[i].x);
                if (res != 1)
                    break;
                pts[i].y = calc_func(choice, pts[i].x);
            }
            if (i == n)
                print_table(pts, n, pname);
            break;

        case 5: // расчёт десяти значений от xmin с шагом dx
            printf("Введите xmin и dx: ");
            res = scanf("%lf %lf", &xmin, &dx);
            if (res != 2 || dx <= 0.0)
                break;
            pts = (point_t*)malloc(TEN_POINTS * sizeof(point_t));
            if (!pts)
                break;
            for (i = 0; i < TEN_POINTS; i++) {
                pts[i].x = xmin + i * dx;
                pts[i].y = calc_func(choice, pts[i].x);
            }
            print_table(pts, TEN_POINTS, pname);
            break;

        case 6: // генерация и расчёт N случайных аргументов на [xmin; xmax]
            printf("Введите xmin, xmax и N: ");
            res = scanf("%lf %lf %d", &xmin, &xmax, &n);
            if (res != 3 || xmin >= xmax || n <= 0 || n > MAX_POINTS)
                break;
            pts = (point_t*)malloc(n * sizeof(point_t));
            if (!pts)
                break;
            for (i = 0; i < n; i++) {
                pts[i].x = xmin + (xmax - xmin) * ((double)rand() / RAND_MAX);
                pts[i].y = calc_func(choice, pts[i].x);
            }
            print_table(pts, n, pname);
            break;

        case 7: // сортировка допустимых значений таблицы по y
            printf("Сортировка (a - по возрастанию, d - по убыванию): ");
            res = scanf(" %c", &sort_c);
            if (res != 1 || (sort_c != 'a' && sort_c != 'A' && sort_c != 'd' && sort_c != 'D')) {
                printf("Ошибка: введите 'a' или 'd'.\n");
                break;
            }
            pts = (point_t*)malloc(n * sizeof(point_t));
            if (!pts)
                break;
            count = 0;
            for (i = 0; i < n; i++) {
                x = xmin + (first + i) * dx;
                y = calc_func(choice, x);
                if (isfinite(y)) {
                    pts[count].x = x;
                    pts[count].y = y;
                    count++;
                }
            }
            sort_func(pts, count, sort_c);
            print_table(pts, count, pname);
            break;

        case 8: // вставка двух элементов до и после максимума по y
            pts = (point_t*)malloc((n + 2) * sizeof(point_t));
            if (!pts)
                break;
            count = 0;
            for (i = 0; i < n; i++) {
                x = xmin + (first + i) * dx;
                y = calc_func(choice, x);
                if (isfinite(y)) {
                    pts[count].x = x;
                    pts[count].y = y;
                    count++;
                }
            }
            printf("Введите x (после максимума): ");
            res = scanf("%lf", &after.x);
            if (res != 1)
                break;
            after.y = calc_func(choice, after.x);

            printf("Введите x (перед максимумом): ");
            res = scanf("%lf", &before.x);
            if (res != 1)
                break;
            before.y = calc_func(choice, before.x);

            count = insert_at(pts, count, before, after);
            print_table(pts, count, pname);
            break;

        default: // обработка несуществующего пункта меню
            printf("Нет такого пункта.\n");
        }

        // Освобождение памяти
        free(pts);
    }

    return 0;
}

// Вычисляет значение функции Y(x) = ln(x^2) - x + 4.
// x - значение аргумента функции.
// Возвращает вычисленное значение Y(x).
double func_y(double x) {
    return log(x * x) - x + 4.0;
}

// Вычисляет значение кусочной функции V(x) с учётом погрешности границ.
// x - значение аргумента функции.
// Возвращает вычисленное значение V(x).
double func_v(double x) {
    if (x <= -1.0 + EPS)
        return 1.0 + x;
    if (x > 1.0 + EPS)
        return fabs(x);
    return sin(x);
}
// Вычисляет значение выбранной функции с проверкой ОДЗ.
// choice - номер функции (1 - Y(x), 2 - V(x));
// x - значение аргумента.
// Возвращает вычисленное значение или HUGE_VAL при выходе за ОДЗ.
double calc_func(int choice, double x) {
    if (choice == 1) {
        if (fabs(x) <= EPS)
            return HUGE_VAL;
        return func_y(x);
    }
    return func_v(x);
}
// Сортирует массив точек методом пузырька по полю y.
// parr - указатель на массив структур point_t;
// n - количество элементов в массиве;
// c - направление сортировки ('a'/'A' - по возрастанию, 'd'/'D' - по убыванию).
void sort_func(point_t* parr, int n, char c) {
    int i, j;
    point_t tmp; // временная переменная для обмена элементов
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
// Находит максимальный элемент по y и вставляет after после него, а before перед ним.
// parr - указатель на массив точек (выделен с запасом на 2 элемента);
// n - текущее количество элементов в массиве;
// before - элемент для вставки перед максимумом;
// after - элемент для вставки после максимума.
// Возвращает новый размер массива (n + 2) или исходный n, если массив пуст.
int insert_at(point_t* parr, int n, point_t before, point_t after) {
    int i;
    int idx_max = 0; // индекс элемента с максимальным значением y
    if (n <= 0)
        return n;
    // 1. Поиск индекса максимального элемента по значению y
    for (i = 1; i < n; i++) {
        if (parr[i].y > parr[idx_max].y)
            idx_max = i;
    }
    // 2. Сдвиг хвоста массива вправо и вставка элемента after после максимума
    for (i = n; i > idx_max + 1; i--)
        parr[i] = parr[i - 1];
    parr[idx_max + 1] = after;
    n++;
    // 3. Сдвиг элементов вправо и вставка элемента before перед максимумом
    for (i = n; i > idx_max; i--)
        parr[i] = parr[i - 1];
    parr[idx_max] = before;
    n++;
    return n;
}
// Выводит таблицу значений аргумента и функции в консоль.
// parr - указатель на массив вычисленных точек;
// n - количество точек для вывода;
// pname - строковое название функции для заголовка таблицы.
void print_table(point_t* parr, int n, char* pname) {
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
// parr - указатель на массив вычисленных точек;
// n - количество точек;
// pname - строковое название функции для заголовка графика.
void print_graph(point_t* parr, int n, char* pname) {
    int i, col;
    int axis_col = -1; // позиция столбца оси y = 0 (-1 если ось вне диапазона)
    int point_col;     // позиция столбца текущей точки графика
    int has_val = 0;   // флаг наличия хотя бы одной допустимой точки
    double ymin = 0.0; // минимальное значение y на промежутке
    double ymax = 0.0; // максимальное значение y на промежутке
    double yr;         // размах значений (ymax - ymin)
    // 1. Поиск минимального и максимального значений y среди допустимых точек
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
    // 2. Расчёт масштаба и столбца для оси y = 0
    yr = ymax - ymin;
    if (ymin <= 0.0 && ymax >= 0.0 && yr > EPS)
        axis_col = (int)(-ymin / yr * (GRAPH_WIDTH - 1) + 0.5);
    // 3. Построчная отрисовка графика (ось X направлена вниз, ось Y - вправо)
    printf("\nГрафик %s (y от %.4f до %.4f)\n", pname, ymin, ymax);
    for (i = 0; i < n; i++) {
        point_col = -1;
        if (isfinite(parr[i].y)) {
            // Перевод значения y в номер столбца от 0 до GRAPH_WIDTH - 1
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
