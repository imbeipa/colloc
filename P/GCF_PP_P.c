#include "../include_DM.h"

/*
  Автор: Еремченко Пётр
  Группа: 5388
*/

/*
  is_zero_p

  Проверяет, является ли многочлен нулевым.

  Параметры:
    1) NUMBP* p — указатель на многочлен

  Возвращаемое значение:
    1 — многочлен равен нулю
    0 — многочлен не равен нулю
*/
static int is_zero_p(NUMBP* p) {
    if (!p || !p->C)
        return 1;

    if (p->m == 0) {
        if (!p->C[0].a.A || p->C[0].a.n <= 0)
            return 1;

        for (int i = 0; i < p->C[0].a.n; i++) {
            if (p->C[0].a.A[i] != 0)
                return 0;
        }

        return 1;
    }

    return 0;
}

/*
  copy_q_local

  Создаёт глубокую копию рационального числа.

  Параметры:
    1) const NUMBQ* src — исходное рациональное число

  Возвращаемое значение:
    NUMBQ* — копия числа
    NULL — при ошибке выделения памяти
*/
static NUMBQ* copy_q_local(const NUMBQ* src) {
    if (!src)
        return NULL;

    NUMBQ* dst = (NUMBQ*)malloc(sizeof(NUMBQ));
    if (!dst)
        return NULL;

    dst->a.b = src->a.b;
    dst->a.n = src->a.n;
    dst->a.A = (int*)malloc(src->a.n * sizeof(int));
    if (!dst->a.A) {
        free(dst);
        return NULL;
    }
    memcpy(dst->a.A, src->a.A, src->a.n * sizeof(int));

    dst->b.n = src->b.n;
    dst->b.A = (int*)malloc(src->b.n * sizeof(int));
    if (!dst->b.A) {
        free(dst->a.A);
        free(dst);
        return NULL;
    }
    memcpy(dst->b.A, src->b.A, src->b.n * sizeof(int));

    return dst;
}

/*
  free_polynom

  Освобождает память, выделенную под многочлен.
*/
static void free_polynom(NUMBP* p) {
    if (!p)
        return;

    if (p->C) {
        for (int i = 0; i <= p->m; i++) {
            free(p->C[i].a.A);
            free(p->C[i].b.A);
        }
        free(p->C);
    }

    free(p);
}

/*
  copy_polynom

  Создаёт глубокую копию многочлена.

  Параметры:
    1) NUMBP* src — исходный многочлен

  Возвращаемое значение:
    NUMBP* — копия многочлена
    NULL — при ошибке
*/
static NUMBP* copy_polynom(NUMBP* src) {
    if (!src || !src->C)
        return NULL;

    NUMBP* dst = (NUMBP*)malloc(sizeof(NUMBP));
    if (!dst)
        return NULL;

    dst->m = src->m;
    dst->C = (NUMBQ*)malloc((src->m + 1) * sizeof(NUMBQ));
    if (!dst->C) {
        free(dst);
        return NULL;
    }

    for (int i = 0; i <= src->m; i++) {
        NUMBQ* copy = copy_q_local(&src->C[i]);
        if (!copy) {
            for (int j = 0; j < i; j++) {
                free(dst->C[j].a.A);
                free(dst->C[j].b.A);
            }
            free(dst->C);
            free(dst);
            return NULL;
        }

        dst->C[i] = *copy;
        free(copy);
    }

    return dst;
}

/*
  GCF_PP_P

  Вычисляет наибольший общий делитель двух многочленов
  с помощью алгоритма Евклида.

  Параметры:
    1) NUMBP* a — первый многочлен
    2) NUMBP* b — второй многочлен

  Возвращаемое значение:
    NUMBP* — НОД многочленов
    NULL — при ошибке
*/
NUMBP* GCF_PP_P(NUMBP* a, NUMBP* b) {
    if (!a || !b || !a->C || !b->C)
        return NULL;

    /* Создаём рабочие копии многочленов */
    NUMBP* temp_a = copy_polynom(a);
    NUMBP* temp_b = copy_polynom(b);

    if (!temp_a || !temp_b) {
        free_polynom(temp_a);
        free_polynom(temp_b);
        return NULL;
    }

    /* Основной цикл алгоритма Евклида */
    while (!is_zero_p(temp_a) && !is_zero_p(temp_b)) {
        if (temp_a->m >= temp_b->m) {
            NUMBP* new_a = MOD_PP_P(temp_a, temp_b);
            if (!new_a) {
                free_polynom(temp_a);
                free_polynom(temp_b);
                return NULL;
            }

            free_polynom(temp_a);
            temp_a = new_a;
        } else {
            NUMBP* new_b = MOD_PP_P(temp_b, temp_a);
            if (!new_b) {
                free_polynom(temp_a);
                free_polynom(temp_b);
                return NULL;
            }

            free_polynom(temp_b);
            temp_b = new_b;
        }
    }

    /* Возвращаем ненулевой многочлен */
    if (is_zero_p(temp_a)) {
        free_polynom(temp_a);
        return temp_b;
    } else {
        free_polynom(temp_b);
        return temp_a;
    }
}