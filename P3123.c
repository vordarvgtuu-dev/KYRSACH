/*
 * Автор: Воропаева Дарья, группа бИД-261
 * Назначение: табулирование функций, построение графика,
 * сортировка и вставка элементов в таблицу значений.
 */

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
#define INSERT_EXTRA 2
#define Y_OFFSET 4.0
#define V_BOUND 1.0
#define ROUND_ADD 0.5
#define RAND_SCALE 32767.0
#define STATUS_OK 0
#define STATUS_UNDEF 1
#define STATUS_OVF 2
#define MENU_Y 1
#define MENU_V 2
#define ACT_PT 1
#define ACT_TBL 2
#define ACT_GR 3
#define ACT_ARR 4
#define ACT_TEN 5
#define ACT_RND 6
#define ACT_SRT 7
#define ACT_INS 8

typedef double (*math_func)(double);

typedef struct {
	double x;      /* значение аргумента */
	double y;      /* значение функции */
	int status;    /* статус: 0 - норма, 1 - не определена, 2 - переполнение */
} point_t;

double func_y(double x);
double func_v(double x);
int calc_func(math_func pf, double x, double* presult);
int table_func(math_func pf, double xmin, double xmax, double dx, point_t* parr, int max_n);
void sort_func(point_t* parr, int n, char c);
void insert_at(point_t* parr, int* pn, point_t before, point_t after);
void print_graph(math_func pf, const char* pname, double xmin, double xmax, double dx, int type);

/*
 * Управляет диалогом с пользователем, организует ввод данных,
 * выбор функции и режима работы (расчёт, таблица, график, сортировка, вставка).
 * Возвращает 0 при успешном завершении программы.
 */
int main(void) {
	int choice, action, type;                /* пункты меню и тип промежутка */
	int i, k, n, m, nn, total, first_idx, last_idx; /* счётчики, размеры и индексы */
	int n_to_print, need_print, cnt_def, cnt_ovf, st, ch; /* печать, статусы и буфер */
	double xmin, xmax, dx, x, y, ylo, yhi, steps; /* границы, шаг, значения и шаги */
	math_func pf;                            /* указатель на выбранную функцию */
	const char* pname;                       /* строковое имя функции */
	point_t* ppts, * psorted, before, after;  /* динамические массивы и вставки */
	point_t* ptable;                         /* указатель на таблицу для вывода */
	char sort_c;                             /* направление сортировки ('a'/'d') */

	system("chcp 1251");
	srand((unsigned)time(0));
	printf("Программа: табулирование, график, сортировка, вставка.\n");
	printf("Выполнила: Воропаева Дарья, группа бИД-261.\n");

	do {
		need_print = 0;
		n_to_print = 0;
		ppts = 0;
		psorted = 0;
		ptable = 0;

		printf("\n1 - Y(x) = ln(x^2) - x + 4\n");
		printf("2 - V(x) - кусочная функция\n");
		printf("0 - выход\nВаш выбор: ");
		if (scanf("%d", &choice) != 1) {
			while ((ch = getchar()) != '\n');
			printf("Ошибка: нужно ввести число.\n");
			choice = -1;
			continue;
		}
		while ((ch = getchar()) != '\n');

		if (choice == 0) {
			printf("Работа программы завершена.\n");
			break;
		}
		if (choice != MENU_Y && choice != MENU_V) {
			printf("Нет такого пункта меню.\n");
			continue;
		}

		pf = (choice == MENU_Y) ? func_y : func_v;
		pname = (choice == MENU_Y) ? "Y(x)" : "V(x)";

		printf("\n1 - значение в точке\n2 - таблица\n3 - график\n");
		printf("4 - набор введённых аргументов\n5 - десять значений\n");
		printf("6 - N случайных аргументов\n7 - ПЗ2: сортировка\n");
		printf("8 - вставить два элемента\nВаш выбор: ");
		if (scanf("%d", &action) != 1 || action < ACT_PT || action > ACT_INS) {
			while ((ch = getchar()) != '\n');
			printf("Ошибка: выберите пункт от 1 до 8.\n");
			continue;
		}
		while ((ch = getchar()) != '\n');

		if (action == ACT_TBL || action == ACT_GR ||
			action == ACT_SRT || action == ACT_INS) {
			type = 1;
			if (action == ACT_TBL || action == ACT_GR) {
				printf("Тип промежутка (1: [a;b], 2: (a;b), 3: [a;b), 4: (a;b]): ");
				if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
					while ((ch = getchar()) != '\n');
					printf("Нет такого типа промежутка.\n");
					continue;
				}
				while ((ch = getchar()) != '\n');
			}
			printf("Введите xmin, xmax и dx: ");
			if (scanf("%lf %lf %lf", &xmin, &xmax, &dx) != 3 ||
				dx <= 0.0 || xmin > xmax ||
				((action == ACT_SRT || action == ACT_INS) && xmin == xmax) ||
				((action == ACT_TBL || action == ACT_GR) && xmin == xmax && type != 1)) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка: некорректные границы или шаг.\n");
				continue;
			}
			while ((ch = getchar()) != '\n');
			steps = (xmax - xmin) / dx + EPS;
			if (steps < 0.0)
				total = 0;
			else if (steps >= MAX_POINTS)
				total = MAX_POINTS + 1;
			else
				total = (int)steps + 1;
			if ((action == ACT_INS && total > MAX_POINTS - INSERT_EXTRA) ||
				(action != ACT_INS && total > MAX_POINTS)) {
				printf("Ошибка: слишком много точек.\n");
				continue;
			}
		}

		switch (action) {
		case ACT_PT: /* расчёт значения в одной точке */
			printf("Введите x: ");
			if (scanf("%lf", &x) != 1) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка.\n");
				break;
			}
			while ((ch = getchar()) != '\n');
			st = calc_func(pf, x, &y);
			if (st == STATUS_UNDEF)
				printf("%s не определена в x = %g\n", pname, x);
			else if (st == STATUS_OVF)
				printf("Переполнение %s при x = %g\n", pname, x);
			else
				printf("%s = %.6f при x = %g\n", pname, y, x);
			break;

		case ACT_TBL:
		case ACT_GR: /* построение таблицы или графика на промежутке */
			first_idx = (type == 2 || type == 4) ? 1 : 0;
			last_idx = total - 1;
			if ((type == 2 || type == 3) &&
				fabs(xmin + (total - 1) * dx - xmax) < dx * END_EPS)
				last_idx = total - 2;
			if (first_idx > last_idx) {
				printf("Нет точек на промежутке.\n");
				break;
			}
			if (action == ACT_TBL) {
				ppts = (point_t*)malloc((last_idx - first_idx + 1) * sizeof(point_t));
				if (!ppts) {
					printf("Ошибка выделения памяти.\n");
					break;
				}
				k = 0;
				for (i = first_idx; i <= last_idx; i++) {
					ppts[k].x = xmin + i * dx;
					st = calc_func(pf, ppts[k].x, &ppts[k].y);
					ppts[k].status = st;
					k++;
				}
				printf("\nТаблица значений %s\n", pname);
				ptable = ppts;
				n_to_print = k;
				need_print = 1;
			}
			else
				print_graph(pf, pname, xmin, xmax, dx, type);
			break;

		case ACT_ARR: /* расчёт по набору аргументов с клавиатуры */
			printf("Сколько аргументов (1..%d)? ", MAX_POINTS);
			if (scanf("%d", &m) != 1 || m <= 0 || m > MAX_POINTS) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка.\n");
				break;
			}
			while ((ch = getchar()) != '\n');
			ppts = (point_t*)malloc(m * sizeof(point_t));
			if (!ppts) {
				printf("Ошибка выделения памяти.\n");
				break;
			}
			for (k = 0; k < m; k++) {
				printf("Введите x[%d]: ", k + 1);
				if (scanf("%lf", &ppts[k].x) != 1) {
					while ((ch = getchar()) != '\n');
					printf("Ошибка, повторите.\n");
					k--;
					continue;
				}
				while ((ch = getchar()) != '\n');
				st = calc_func(pf, ppts[k].x, &ppts[k].y);
				ppts[k].status = st;
			}
			printf("\nТаблица для введённого набора\n");
			ptable = ppts;
			n_to_print = m;
			need_print = 1;
			break;

		case ACT_TEN: /* расчёт десяти значений от xmin с шагом dx */
			printf("Введите xmin и dx: ");
			if (scanf("%lf %lf", &xmin, &dx) != 2 || dx <= 0.0) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка.\n");
				break;
			}
			while ((ch = getchar()) != '\n');
			ppts = (point_t*)malloc(TEN_POINTS * sizeof(point_t));
			if (!ppts) {
				printf("Ошибка выделения памяти.\n");
				break;
			}
			cnt_def = 0;
			cnt_ovf = 0;
			ylo = 0.0;
			yhi = 0.0;
			for (k = 0; k < TEN_POINTS; k++) {
				ppts[k].x = xmin + k * dx;
				st = calc_func(pf, ppts[k].x, &ppts[k].y);
				ppts[k].status = st;
				if (st == STATUS_OK) {
					if (cnt_def == 0) {
						ylo = ppts[k].y;
						yhi = ppts[k].y;
					}
					else {
						if (ppts[k].y < ylo) ylo = ppts[k].y;
						if (ppts[k].y > yhi) yhi = ppts[k].y;
					}
					cnt_def++;
				}
				else if (st == STATUS_OVF)
					cnt_ovf++;
			}
			printf("\nДесять значений %s от %g с шагом %g\n", pname, xmin, dx);
			ptable = ppts;
			n_to_print = TEN_POINTS;
			need_print = 1;
			break;

		case ACT_RND: /* генерация и расчёт N случайных аргументов */
			printf("Введите xmin, xmax и N: ");
			if (scanf("%lf %lf %d", &xmin, &xmax, &nn) != 3 ||
				xmin >= xmax || nn <= 0 || nn > MAX_POINTS) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка.\n");
				break;
			}
			while ((ch = getchar()) != '\n');
			ppts = (point_t*)malloc(nn * sizeof(point_t));
			if (!ppts) {
				printf("Ошибка выделения памяти.\n");
				break;
			}
			for (k = 0; k < nn; k++) {
				ppts[k].x = xmin + (xmax - xmin) * ((double)rand() / RAND_SCALE);
				st = calc_func(pf, ppts[k].x, &ppts[k].y);
				ppts[k].status = st;
			}
			printf("\nТаблица для %d случайных аргументов\n", nn);
			ptable = ppts;
			n_to_print = nn;
			need_print = 1;
			break;
		case ACT_SRT: /* заполнение и сортировка таблицы значений */
			printf("Вид сортировки (a - по возрастанию, d - по убыванию): ");
			if (scanf(" %c", &sort_c) != 1 ||
				(sort_c != 'a' && sort_c != 'A' && sort_c != 'd' && sort_c != 'D')) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка.\n");
				break;
			}
			while ((ch = getchar()) != '\n');
			psorted = (point_t*)malloc(total * sizeof(point_t));
			if (!psorted) {
				printf("Ошибка выделения памяти.\n");
				break;
			}
			n = table_func(pf, xmin, xmax, dx, psorted, total);
			sort_func(psorted, n, sort_c);
			printf("\nОтсортированная таблица (%s)\n",
				(sort_c == 'a' || sort_c == 'A') ? "по возрастанию" : "по убыванию");
			ptable = psorted;
			n_to_print = n;
			need_print = 1;
			break;


		case ACT_INS: /* вставка двух элементов относительно максимума */
			ppts = (point_t*)malloc(total * sizeof(point_t));
			if (!ppts) {
				printf("Ошибка выделения памяти.\n");
				break;
			}
			n = table_func(pf, xmin, xmax, dx, ppts, total);
			if (n == 0) {
				printf("Нет точек.\n");
				break;
			}
			printf("Введите x (после максимума): ");
			if (scanf("%lf", &x) != 1) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка.\n");
				break;
			}
			while ((ch = getchar()) != '\n');
			after.x = x;
			st = calc_func(pf, x, &after.y);
			after.status = st;
			printf("Введите x (перед максимумом): ");
			if (scanf("%lf", &x) != 1) {
				while ((ch = getchar()) != '\n');
				printf("Ошибка.\n");
				break;
			}
			while ((ch = getchar()) != '\n');
			before.x = x;
			st = calc_func(pf, x, &before.y);
			before.status = st;
			ptable = (point_t*)realloc(ppts, (n + INSERT_EXTRA) * sizeof(point_t));
			if (!ptable) {
				printf("Ошибка расширения памяти.\n");
				break;
			}
			ppts = ptable;
			insert_at(ppts, &n, before, after);
			printf("\nТаблица после вставки\n");
			ptable = ppts;
			n_to_print = n;
			need_print = 1;
			break;

		default: /* обработка неверного пункта меню */
			printf("Нет такого пункта.\n");
			break;
		}

		if (need_print) {
			printf(".------------.-----------------.\n");
			printf("|     %-6s |      %-10s |\n", "x", pname);
			printf(".------------.-----------------.\n");
			for (i = 0; i < n_to_print; i++) {
				if (ptable[i].status == STATUS_UNDEF)
					printf("| %10.4f | %15s |\n", ptable[i].x, "не определена");
				else if (ptable[i].status == STATUS_OVF)
					printf("| %10.4f | %15s |\n", ptable[i].x, "переполнение");
				else
					printf("| %10.4f | %15.6f |\n", ptable[i].x, ptable[i].y);
			}
			printf(".------------.-----------------.\n");
			if (action == ACT_TEN) {
				printf("определено: %d, переполнено: %d", cnt_def, cnt_ovf);
				if (cnt_def > 0)
					printf(", y_min = %.6f, y_max = %.6f", ylo, yhi);
				printf("\n");
			}
			else if (action == ACT_SRT && n < total) {
				printf("Внимание: %d точек не вошли.\n", total - n);
			}
		}
		if (ppts) free(ppts);
		if (psorted) free(psorted);
	} while (choice != 0);

	return 0;
}

/*
 * Вычисляет Y(x) = ln(x^2) - x + 4.
 * x - аргумент.
 * Возвращает значение функции.
 */
double func_y(double x) {
	return log(x * x) - x + Y_OFFSET;
}

/*
 * Вычисляет кусочную V(x): |x| при |x| > 1, 1 + x при x <= -1, sin(x) иначе.
 * x - аргумент.
 * Возвращает значение функции.
 */
double func_v(double x) {
	if (fabs(x) > V_BOUND)
		return fabs(x);
	else if (x <= -V_BOUND)
		return V_BOUND + x;
	else
		return sin(x);
}

/*
 * Проверяет область определения и переполнение.
 * pf - функция, x - аргумент, presult - для значения.
 * Возвращает 0 - ok, 1 - не определена, 2 - переполнение.
 */
int calc_func(math_func pf, double x, double* presult) {
	double val;
	if (pf == func_y && fabs(x) <= EPS)
		return STATUS_UNDEF;
	val = pf(x);
	if (!isfinite(val))
		return STATUS_OVF;
	*presult = val;
	return STATUS_OK;
}

/*
 * Заполняет массив точками на [xmin; xmax] с шагом dx.
 * pf - функция, xmin/xmax - границы, dx - шаг,
 * parr - массив, max_n - максимум точек.
 * Возвращает число заполненных точек.
 */
int table_func(math_func pf, double xmin, double xmax, double dx,
	point_t* parr, int max_n) {
	int total, i, k, st;
	double x, y, steps;
	steps = (xmax - xmin) / dx + EPS;
	if (steps < 0.0)
		return 0;
	total = (steps >= max_n) ? max_n : (int)steps + 1;
	if (total > max_n)
		total = max_n;
	k = 0;
	for (i = 0; i < total; i++) {
		x = xmin + i * dx;
		st = calc_func(pf, x, &y);
		if (st == STATUS_OK) {
			parr[k].x = x;
			parr[k].y = y;
			parr[k].status = STATUS_OK;
			k++;
		}
	}
	return k;
}

/*
 * Сортирует точки пузырьком по y.
 * parr - массив, n - количество, c - направление (a/A - вверх).
 */
void sort_func(point_t* parr, int n, char c) {
	int asc, i, j, need_swap;
	point_t tmp;
	if (n <= 1)
		return;
	asc = (c == 'a' || c == 'A');
	for (i = 0; i < n - 1; i++) {
		for (j = 0; j < n - i - 1; j++) {
			need_swap = asc ? (parr[j].y > parr[j + 1].y)
				: (parr[j].y < parr[j + 1].y);
			if (need_swap) {
				tmp = parr[j];
				parr[j] = parr[j + 1];
				parr[j + 1] = tmp;
			}
		}
	}
}

/*
 * Находит максимум по y, вставляет after после него и before перед ним.
 * parr - массив, pn - количество (увеличивается на 2),
 * before/after - вставляемые элементы.
 */
void insert_at(point_t* parr, int* pn, point_t before, point_t after) {
	int i, idx_max;
	if (*pn <= 0)
		return;
	idx_max = 0;
	for (i = 1; i < *pn; i++)
		if (parr[i].y > parr[idx_max].y)
			idx_max = i;
	for (i = *pn; i > idx_max + 1; i--)
		parr[i] = parr[i - 1];
	parr[idx_max + 1] = after;
	(*pn)++;
	for (i = *pn; i > idx_max; i--)
		parr[i] = parr[i - 1];
	parr[idx_max] = before;
	(*pn)++;
}

/*
 * Строит график функции символами '*' с осью '|' в y = 0.
 * pf - функция, pname - имя, xmin/xmax - границы, dx - шаг,
 * type - тип промежутка (1..4).
 */
void print_graph(math_func pf, const char* pname, double xmin, double xmax,
	double dx, int type) {
	int i, first_idx, last_idx, total, has_val, axis_col, point_col, col;
	double steps, x, y, ymin, ymax, yr, sc;

	steps = (xmax - xmin) / dx + EPS;
	if (steps < 0.0)
		total = 0;
	else if (steps >= MAX_POINTS)
		total = MAX_POINTS + 1;
	else
		total = (int)steps + 1;
	if (total > MAX_POINTS) {
		printf("Слишком много точек.\n");
		return;
	}
	first_idx = (type == 2 || type == 4) ? 1 : 0;
	last_idx = total - 1;
	if ((type == 2 || type == 3) &&
		fabs(xmin + (total - 1) * dx - xmax) < dx * END_EPS)
		last_idx = total - 2;
	if (first_idx > last_idx) {
		printf("Нет точек на промежутке.\n");
		return;
	}
	has_val = 0;
	ymin = 0.0;
	ymax = 0.0;
	for (i = first_idx; i <= last_idx; i++) {
		x = xmin + i * dx;
		if (calc_func(pf, x, &y) == STATUS_OK) {
			if (!has_val) {
				ymin = y;
				ymax = y;
				has_val = 1;
			}
			else {
				if (y < ymin) ymin = y;
				if (y > ymax) ymax = y;
			}
		}
	}
	if (!has_val) {
		printf("Функцию нельзя вычислить.\n");
		return;
	}
	yr = ymax - ymin;
	sc = (double)(GRAPH_WIDTH - 1);
	if (ymin <= 0.0 && ymax >= 0.0) {
		axis_col = (fabs(yr) < EPS) ? GRAPH_WIDTH / 2
			: (int)(-ymin / yr * sc + ROUND_ADD);
		if (axis_col < 0) axis_col = 0;
		else if (axis_col >= GRAPH_WIDTH) axis_col = GRAPH_WIDTH - 1;
	}
	else {
		axis_col = -1;
	}
	printf("\nГрафик %s (y от %.4f до %.4f, '|' - ось y = 0)\n\n",
		pname, ymin, ymax);
	for (i = first_idx; i <= last_idx; i++) {
		x = xmin + i * dx;
		if (calc_func(pf, x, &y) == STATUS_OK) {
			point_col = (fabs(yr) < EPS) ? GRAPH_WIDTH / 2
				: (int)((y - ymin) / yr * sc + ROUND_ADD);
			if (point_col < 0) point_col = 0;
			else if (point_col >= GRAPH_WIDTH) point_col = GRAPH_WIDTH - 1;
		}
		else {
			point_col = -1;
		}
		printf("%10.4f :", x);
		for (col = 0; col < GRAPH_WIDTH; col++) {
			if (col == point_col) putchar('*');
			else if (col == axis_col) putchar('|');
			else putchar(' ');
		}
		putchar('\n');
	}
}
