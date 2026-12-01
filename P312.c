#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <float.h>
#include <stdlib.h>
#include <time.h>

#define EPS 1e-9
#define GRAPH_WIDTH 60
#define MAX_POINTS 500


typedef double (*math_func)(double);


typedef struct {
    double x;
    double y;
} point_t;


double func_y(double x);
double func_v(double x);
int calc_func(math_func f, double x, double* result);
void clear_buf(void);
int count_points(double xmin, double xmax, double dx);
int get_start_idx(int type);
int get_end_idx(int type, double xmin, double xmax, double dx, int n);
int table_func(math_func f, double xmin, double xmax, double dx, point_t* arr, int max_n);
void sort_func(point_t* arr, int n, char c);
double find_min(math_func f, double xmin, double dx, int i_first, int i_last);
double find_max(math_func f, double xmin, double dx, int i_first, int i_last);
int y_to_col(double y, double ymin, double ymax, int width);

int find_max_index(const point_t* arr, int n);
void insert_at(point_t* arr, int* n, int pos, point_t value);

int main(void) {
    int choice, action, type;
    double xmin, xmax, dx, x, y;
    math_func f;
    const char* name;

    point_t pts[MAX_POINTS];
    point_t sorted_pts[MAX_POINTS];
    point_t before, after;
    point_t* table_to_print;


    int n_to_print;
    int need_print_table;

    int i, k, n, m, nn, n_valid, n_total;
    int i_first, i_last;

    int cnt_def, cnt_ovf;
    double ylo, yhi;
    char sort_c;
    int st;
    int idx_max;


    int axis_col;
    int point_col;
    int col;

    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    do {

        need_print_table = 0;
        n_to_print = 0;
        table_to_print = pts;

        printf("\nПрограмма: Табулирование функции\n");
        printf("Выполнила: Воропаева Дарья бИД-261\n");
        printf("1 - Y(x) = ln(x^2) - x + 4\n");
        printf("2 - V(x) - кусочная функция\n");
        printf("0 - выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1) {
            clear_buf();
            printf("Ошибка: нужно ввести число.\n");
            choice = -1;
            continue;
        }
        clear_buf();

        if (choice == 0) {
            printf("Работа программы завершена.\n");
            break;
        }
        if (choice != 1 && choice != 2) {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        f = (choice == 1) ? func_y : func_v;
        name = (choice == 1) ? "Y(x)" : "V(x)";

        printf("\nЧто сделать с функцией %s?\n", name);
        printf("1 - вычислить значение в точке\n");
        printf("2 - таблица значений\n");
        printf("3 - график\n");
        printf("4 - набор введённых аргументов\n");
        printf("5 - десять значений от xmin с шагом dx\n");
        printf("6 - N случайных аргументов на промежутке\n");
        printf("7 - ПЗ2: таблица с сортировкой\n");
        printf("8 - вставить два элемента относительно максимального\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &action) != 1 || action < 1 || action > 8) {
            clear_buf();
            printf("Ошибка: выберите пункт от 1 до 8.\n");
            continue;
        }
        clear_buf();


        if (action == 1) {
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1) {
                clear_buf();
                printf("Ошибка: нужно ввести число.\n");
                continue;
            }
            clear_buf();

            st = calc_func(f, x, &y);
            if (st == 1)
                printf("%s не определена в точке x = %g\n", name, x);
            else if (st == 2)
                printf("Значение %s в точке x = %g не помещается в double\n", name, x);
            else
                printf("%s = %.6f при x = %g\n", name, y, x);

            continue;
        }

        if (action == 4) {
            printf("Сколько аргументов ввести (1..%d)? ", MAX_POINTS);
            if (scanf("%d", &m) != 1 || m <= 0 || m > MAX_POINTS) {
                clear_buf();
                printf("Ошибка: некорректное количество.\n");
                continue;
            }
            clear_buf();

            for (k = 0; k < m; k++) {
                printf("Введите x[%d]: ", k + 1);
                if (scanf("%lf", &pts[k].x) != 1) {
                    clear_buf();
                    printf("Ошибка ввода. Повторите.\n");
                    k--;
                    continue;
                }
                clear_buf();

                st = calc_func(f, pts[k].x, &y);
                if (st == 0)
                    pts[k].y = y;
                else if (st == 1)
                    pts[k].y = NAN;
                else
                    pts[k].y = INFINITY;
            }

            printf("\nТаблица значений для введённого набора аргументов\n");
            table_to_print = pts;
            n_to_print = m;
            need_print_table = 1;
        }

        else if (action == 5) {
            printf("Введите xmin и dx: ");
            if (scanf("%lf %lf", &xmin, &dx) != 2 || dx <= 0.0) {
                clear_buf();
                printf("Ошибка: введите два числа, dx > 0.\n");
                continue;
            }
            clear_buf();

            cnt_def = 0;
            cnt_ovf = 0;
            ylo = DBL_MAX;
            yhi = -DBL_MAX;



            for (k = 0; k < 10; k++) {
                pts[k].x = xmin + k * dx;
                st = calc_func(f, pts[k].x, &y);
                if (st == 1) {
                    pts[k].y = NAN;
                }
                else if (st == 2) {
                    pts[k].y = INFINITY;
                    cnt_ovf++;

                }
                else {
                    pts[k].y = y;
                    cnt_def++;
                    if (y < ylo) ylo = y;
                    if (y > yhi) yhi = y;
                }
            }

            printf("\nДесять значений функции %s от %g с шагом %g\n", name, xmin, dx);
            table_to_print = pts;
            n_to_print = 10;
            need_print_table = 1;
        }

        else if (action == 6) {
            printf("Введите xmin, xmax и N: ");
            if (scanf("%lf %lf %d", &xmin, &xmax, &nn) != 3 || xmin >= xmax || nn <= 0 || nn > MAX_POINTS) {
                clear_buf();
                printf("Ошибка: проверьте границы и N (1..%d).\n", MAX_POINTS);
                continue;
            }

            clear_buf();

            for (k = 0; k < nn; k++) {
                pts[k].x = xmin + (xmax - xmin) * ((double)rand() / RAND_MAX);
                st = calc_func(f, pts[k].x, &y);
                if (st == 0)
                    pts[k].y = y;
                else if (st == 1)
                    pts[k].y = NAN;
                else
                    pts[k].y = INFINITY;
            }

            printf("\nТаблица значений для %d случайных аргументов на [%.4f; %.4f]\n", nn, xmin, xmax);
            table_to_print = pts;

            n_to_print = nn;
            need_print_table = 1;
        }

        else if (action == 7) {

            printf("Введите xmin, xmax и шаг dx: ");
            if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3 || dx <= 0.0 || xmin >= xmax) {
                clear_buf();
                printf("Ошибка: проверьте xmin, xmax и dx > 0.\n");
                continue;
            }
            clear_buf();



            printf("Вид сортировки (a - по возрастанию, d - по убыванию): ");
            if (scanf(" %c", &sort_c) != 1 ||
                (sort_c != 'a' && sort_c != 'A' && sort_c != 'd' && sort_c != 'D')) {
                clear_buf();
                printf("Ошибка: введите a или d.\n");
                continue;
            }
            clear_buf();

            n_total = count_points(xmin, xmax, dx);
            if (n_total > MAX_POINTS) {
                printf("Внимание: взяты первые %d точек из %d.\n", MAX_POINTS, n_total);
                n_total = MAX_POINTS;
            }


            n_valid = table_func(f, xmin, xmax, dx, sorted_pts, MAX_POINTS);
            sort_func(sorted_pts, n_valid, sort_c);

            printf("\nОтсортированная таблица (%s)\n",
                (sort_c == 'a' || sort_c == 'A') ? "по возрастанию" : "по убыванию");
            table_to_print = sorted_pts;
            n_to_print = n_valid;
            need_print_table = 1;
        }

        else if (action == 8) {
            printf("Введите xmin, xmax и шаг dx (через пробел): ");
            if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3 || dx <= 0.0 || xmin >= xmax) {
                clear_buf();
                printf("Ошибка: проверьте xmin, xmax и dx > 0.\n");
                continue;
            }
            clear_buf();

            n = table_func(f, xmin, xmax, dx, pts, MAX_POINTS);
            if (n == 0) {
                printf("Нет точек для обработки.\n");
                continue;
            }
            if (n + 2 > MAX_POINTS) {
                printf("Ошибка: недостаточно места для вставки (максимум %d точек).\n", MAX_POINTS);
                continue;
            }

            printf("Введите первый x (вставка ПОСЛЕ максимального элемента): ");
            if (scanf("%lf", &x) != 1) {
                clear_buf();
                printf("Ошибка ввода.\n");
                continue;
            }
            clear_buf();

            st = calc_func(f, x, &y);
            after.x = x;
            if (st == 0)
                after.y = y;
            else if (st == 1)
                after.y = NAN;
            else
                after.y = INFINITY;

            printf("Введите второй x (вставка ПЕРЕД максимальным элементом): ");
            if (scanf("%lf", &x) != 1) {
                clear_buf();
                printf("Ошибка ввода.\n");
                continue;
            }
            clear_buf();

            st = calc_func(f, x, &y);
            before.x = x;
            if (st == 0)
                before.y = y;
            else if (st == 1)
                before.y = NAN;
            else
                before.y = INFINITY;

            idx_max = find_max_index(pts, n);

            insert_at(pts, &n, idx_max + 1, after);
            insert_at(pts, &n, idx_max, before);

            printf("\nТаблица после вставки элементов относительно максимума\n");
            table_to_print = pts;
            n_to_print = n;
            need_print_table = 1;
            }


        else {
            printf("Тип промежутка (1: [a;b], 2: (a;b), 3: [a;b), 4: (a;b]): ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
                clear_buf();
                printf("Нет такого типа промежутка.\n");
                continue;
            }
            clear_buf();

            printf("Введите xmin, xmax и шаг dx: ");
            if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3 || dx <= 0.0 ||
                xmin > xmax || (xmin == xmax && type != 1)) {
                clear_buf();
                printf("Ошибка: некорректные границы или шаг.\n");
                continue;
            }
            clear_buf();

            n = count_points(xmin, xmax, dx);
            if (n > MAX_POINTS) {
                printf("Слишком много точек (максимум %d).\n", MAX_POINTS);
                continue;
            }

            i_first = get_start_idx(type);
            i_last = get_end_idx(type, xmin, xmax, dx, n);

            if (i_first > i_last) {
                printf("Нет ни одной точки на промежутке.\n");
                continue;
            }


            if (action == 2) {
                k = 0;
                for (i = i_first; i <= i_last; i++) {
                    pts[k].x = xmin + i * dx;
                    st = calc_func(f, pts[k].x, &y);
                    if (st == 0)
                        pts[k].y = y;
                    else if (st == 1)
                        pts[k].y = NAN;
                    else
                        pts[k].y = INFINITY;
                    k++;
                }

                printf("\nТаблица значений функции %s\n", name);
                table_to_print = pts;
                n_to_print = k;
                need_print_table = 1;
            }

            else if (action == 3) {
                double ymin = find_min(f, xmin, dx, i_first, i_last);
                double ymax = find_max(f, xmin, dx, i_first, i_last);

                if (ymin > ymax) {
                    printf("Функцию нельзя вычислить ни в одной точке.\n");
                    continue;
                }

                if (ymin <= 0.0 && ymax >= 0.0)
                    axis_col = y_to_col(0.0, ymin, ymax, GRAPH_WIDTH);
                else
                    axis_col = -1;

                printf("\nГрафик %s (y от %.4f до %.4f, '|' - ось y = 0)\n\n", name, ymin, ymax);

                for (i = i_first; i <= i_last; i++) {
                    x = xmin + i * dx;
                    if (calc_func(f, x, &y) == 0)
                        point_col = y_to_col(y, ymin, ymax, GRAPH_WIDTH);
                    else
                        point_col = -1;

                    printf("%10.4f :", x);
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
        }



        if (need_print_table) {
            printf(".------------.-----------------.\n");
            printf("|     %s      |      %-10s |\n", "x", name);
            printf(".------------.-----------------.\n");

            for (i = 0; i < n_to_print; i++) {
                if (isnan(table_to_print[i].y))
                    printf("| %10.4f | %15s |\n", table_to_print[i].x, "не определена");

                else if (isinf(table_to_print[i].y))
                    printf("| %10.4f | %15s |\n", table_to_print[i].x, "переполнение");

                else
                    printf("| %10.4f | %15.6f |\n", table_to_print[i].x, table_to_print[i].y);
            }

            printf(".------------.-----------------.\n");
        }


        if (action == 5) {
            printf("определено: %d, переполнено: %d", cnt_def, cnt_ovf);
            if (cnt_def > 0)
                printf(", y_min = %.6f, y_max = %.6f", ylo, yhi);
            printf("\n");
        }

        else if (action == 7) {
            if (n_valid < n_total)
                printf("Внимание: %d точек не определены и не вошли в таблицу.\n", n_total - n_valid);
        }

    } while (choice != 0);

    return 0;
}



double func_y(double x) {
    return log(x * x) - x + 4.0;
}

double func_v(double x) {
    if (fabs(x) > 1.0)
        return fabs(x);
    else if (x <= -1.0)
        return 1.0 + x;
    else
        return sin(x);
}

int calc_func(math_func f, double x, double* result) {
    double val;

    if (f == func_y && fabs(x) <= EPS)
        return 1;

    val = f(x);
    if (!isfinite(val))
        return 2;

    *result = val;
    return 0;
}


void clear_buf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}



int count_points(double xmin, double xmax, double dx) {
    double steps;

    steps = (xmax - xmin) / dx + EPS;
    if (steps >= MAX_POINTS)
        return MAX_POINTS + 1;
    if (steps < 0.0)
        return 0;

    return (int)steps + 1;
}

int get_start_idx(int type) {
    return (type == 2 || type == 4) ? 1 : 0;
}




int get_end_idx(int type, double xmin, double xmax, double dx, int n) {
    int last;

    last = n - 1;
    if ((type == 2 || type == 3) && fabs(xmin + (n - 1) * dx - xmax) < dx * 1e-6)
        last = n - 2;

    return last;
}

int table_func(math_func f, double xmin, double xmax, double dx, point_t* arr, int max_n) {
    int total;
    int k;
    int i;
    double x;
    double y;

    total = count_points(xmin, xmax, dx);
    if (total > max_n)
        total = max_n;
    if (total <= 0)
        total = 1;

    k = 0;
    for (i = 0; i < total; i++) {
        x = xmin + i * dx;
        if (calc_func(f, x, &y) == 0) {
            arr[k].x = x;
            arr[k].y = y;
            k++;
        }
    }

    return k;
}



void sort_func(point_t* arr, int n, char c) {
    int asc;
    int i, j;
    int need_swap;
    point_t tmp;

    if (arr == NULL || n <= 1)
        return;

    asc = (c == 'a' || c == 'A');

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            need_swap = asc ? (arr[j].y > arr[j + 1].y)
                : (arr[j].y < arr[j + 1].y);
            if (need_swap) {
                tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }

}


double find_min(math_func f, double xmin, double dx, int i_first, int i_last) {
    double min;
    double y;
    int i;

    min = DBL_MAX;
    for (i = i_first; i <= i_last; i++) {
        if (calc_func(f, xmin + i * dx, &y) == 0 && y < min)
            min = y;
    }

    return min;
}

double find_max(math_func f, double xmin, double dx, int i_first, int i_last) {
    double max;
    double y;
    int i;

    max = -DBL_MAX;
    for (i = i_first; i <= i_last; i++) {
        if (calc_func(f, xmin + i * dx, &y) == 0 && y > max)
            max = y;
    }

    return max;
}


int y_to_col(double y, double ymin, double ymax, int width) {
    int col;

    if (fabs(ymax - ymin) < EPS)
        return width / 2;


    col = (int)(((y - ymin) / (ymax - ymin)) * (width - 1) + 0.5);
    if (col < 0)
        return 0;
    if (col >= width)
        return width - 1;

    return col;
}



int find_max_index(const point_t* arr, int n) {
    int idx;
    int i;

    idx = 0;
    for (i = 1; i < n; i++) {
        if (arr[i].y > arr[idx].y)
            idx = i;
    }

    return idx;
}



void insert_at(point_t* arr, int* n, int pos, point_t value) {
    int i;

    for (i = *n; i > pos; i--)
        arr[i] = arr[i - 1];


    arr[pos] = value;
    (*n)++;
}
