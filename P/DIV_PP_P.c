/*
    DIV_PP_P – неполное частное от деления многочлена на многочлен.

    Параметры:
        1) const NUMBP* A – делимое
        2) const NUMBP* B – делитель (ненулевой многочлен)

    Возвращает:
        NUMBP* – частное Q = A / B,
        NULL – при ошибке

    Автор: Семенов Максим
    Группа: 5388
*/

#include "../include_DM.h"

/*
    createZeroQ_div

    Создаёт рациональное число 0/1.

    Возвращает:
        NUMBQ* – указатель на число 0/1
        NULL – при ошибке выделения памяти
*/
static NUMBQ* createZeroQ_div(void) {
    NUMBQ* q = (NUMBQ*)malloc(sizeof(NUMBQ));
    if (!q) return NULL;

    q->a.b = 0;
    q->a.n = 1;
    q->a.A = (int*)calloc(1, sizeof(int));
    if (!q->a.A) {
        free(q);
        return NULL;
    }

    q->b.n = 1;
    q->b.A = (int*)malloc(sizeof(int));
    if (!q->b.A) {
        free(q->a.A);
        free(q);
        return NULL;
    }

    q->b.A[0] = 1;
    return q;
}

/*
    createZeroP_div

    Создаёт нулевой многочлен степени 0.

    Возвращает:
        NUMBP* – указатель на нулевой многочлен
        NULL – при ошибке
*/
static NUMBP* createZeroP_div(void) {
    NUMBP* p = (NUMBP*)malloc(sizeof(NUMBP));
    if (!p) return NULL;

    p->m = 0;
    p->C = (NUMBQ*)malloc(sizeof(NUMBQ));
    if (!p->C) {
        free(p);
        return NULL;
    }

    NUMBQ* zero = createZeroQ_div();
    if (!zero) {
        free(p->C);
        free(p);
        return NULL;
    }

    p->C[0] = *zero;
    free(zero);

    return p;
}

/*
    copyP_div

    Создаёт глубокую копию многочлена.

    Параметры:
        1) const NUMBP* src – исходный многочлен

    Возвращает:
        NUMBP* – копия многочлена
        NULL – при ошибке
*/
static NUMBP* copyP_div(const NUMBP* src) {
    if (!src || !src->C) return NULL;

    NUMBP* dst = (NUMBP*)malloc(sizeof(NUMBP));
    if (!dst) return NULL;

    dst->m = src->m;
    dst->C = (NUMBQ*)malloc((dst->m + 1) * sizeof(NUMBQ));
    if (!dst->C) {
        free(dst);
        return NULL;
    }

    for (int i = 0; i <= dst->m; i++) {
        dst->C[i].a.b = src->C[i].a.b;
        dst->C[i].a.n = src->C[i].a.n;
        dst->C[i].a.A = (int*)malloc(src->C[i].a.n * sizeof(int));
        if (!dst->C[i].a.A) {
            for (int j = 0; j < i; j++) {
                free(dst->C[j].a.A);
                free(dst->C[j].b.A);
            }
            free(dst->C);
            free(dst);
            return NULL;
        }
        memcpy(dst->C[i].a.A, src->C[i].a.A,
               src->C[i].a.n * sizeof(int));

        dst->C[i].b.n = src->C[i].b.n;
        dst->C[i].b.A = (int*)malloc(src->C[i].b.n * sizeof(int));
        if (!dst->C[i].b.A) {
            free(dst->C[i].a.A);
            for (int j = 0; j < i; j++) {
                free(dst->C[j].a.A);
                free(dst->C[j].b.A);
            }
            free(dst->C);
            free(dst);
            return NULL;
        }
        memcpy(dst->C[i].b.A, src->C[i].b.A,
               src->C[i].b.n * sizeof(int));
    }

    return dst;
}

/*
    freeP

    Освобождает память, выделенную под многочлен.
*/
void freeP(NUMBP* p) {
    if (!p) return;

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
    freeQ_div

    Освобождает память, выделенную под рациональное число.
*/
static void freeQ_div(NUMBQ* q) {
    if (!q) return;

    free(q->a.A);
    free(q->b.A);
    free(q);
}

/*
    copyQ_div

    Создаёт глубокую копию рационального числа.
*/
static NUMBQ* copyQ_div(NUMBQ* src) {
    if (!src) return NULL;

    NUMBQ* dst = (NUMBQ*)malloc(sizeof(NUMBQ));
    if (!dst) return NULL;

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
    DIV_PP_P

    Вычисляет неполное частное от деления многочлена A на многочлен B.

    Алгоритм:
        1. Создаётся копия делимого R.
        2. Инициализируется частное Q = 0.
        3. Пока степень R не меньше степени B:
           - находится очередной коэффициент частного;
           - формируется одночлен T = q * x^k;
           - R = R - T * B;
           - Q = Q + T.
        4. Возвращается многочлен Q.
*/
NUMBP* DIV_PP_P(const NUMBP* A, const NUMBP* B) {
    if (!A || !B || !A->C || !B->C)
        return NULL;

    /* Если степень делимого меньше степени делителя, частное равно нулю */
    if (A->m < B->m)
        return createZeroP_div();

    /* Остаток R = A */
    NUMBP* R = copyP_div(A);
    if (!R)
        return NULL;

    /* Частное Q = 0 */
    NUMBP* Q = createZeroP_div();
    if (!Q) {
        freeP(R);
        return NULL;
    }

    /* Основной цикл деления */
    while (R->m >= B->m) {
        /* Проверка на нулевой старший коэффициент */
        int r_lead_zero = 1;
        for (int i = 0; i < R->C[R->m].a.n; i++) {
            if (R->C[R->m].a.A[i] != 0) {
                r_lead_zero = 0;
                break;
            }
        }
        if (r_lead_zero)
            break;

        /* k = степень очередного одночлена частного */
        int k = R->m - B->m;

        /* q = старший коэффициент R / старший коэффициент B */
        NUMBQ* ledR = LED_P_Q(R);
        NUMBQ* ledB = LED_P_Q((NUMBP*)B);
        if (!ledR || !ledB) {
            freeQ_div(ledR);
            freeQ_div(ledB);
            freeP(R);
            freeP(Q);
            return NULL;
        }

        NUMBQ* q = DIV_QQ_Q(ledR, ledB);
        freeQ_div(ledR);
        freeQ_div(ledB);

        if (!q) {
            freeP(R);
            freeP(Q);
            return NULL;
        }

        /* Формирование одночлена T = q * x^k */
        NUMBP* T = (NUMBP*)malloc(sizeof(NUMBP));
        if (!T) {
            freeQ_div(q);
            freeP(R);
            freeP(Q);
            return NULL;
        }

        T->m = k;
        T->C = (NUMBQ*)malloc((k + 1) * sizeof(NUMBQ));
        if (!T->C) {
            free(T);
            freeQ_div(q);
            freeP(R);
            freeP(Q);
            return NULL;
        }

        /* Заполняем коэффициенты от 0 до k-1 нулями */
        for (int i = 0; i < k; i++) {
            NUMBQ* zero = createZeroQ_div();
            if (!zero) {
                for (int j = 0; j < i; j++) {
                    free(T->C[j].a.A);
                    free(T->C[j].b.A);
                }
                free(T->C);
                free(T);
                freeQ_div(q);
                freeP(R);
                freeP(Q);
                return NULL;
            }
            T->C[i] = *zero;
            free(zero);
        }

        /* Старший коэффициент одночлена */
        NUMBQ* qcopy = copyQ_div(q);
        freeQ_div(q);

        if (!qcopy) {
            for (int i = 0; i < k; i++) {
                free(T->C[i].a.A);
                free(T->C[i].b.A);
            }
            free(T->C);
            free(T);
            freeP(R);
            freeP(Q);
            return NULL;
        }

        T->C[k] = *qcopy;
        free(qcopy);

        /* Вычисляем term = T * B */
        NUMBP* B_shifted = MUL_Pxk_P((NUMBP*)B, k);
        if (!B_shifted) {
            for (int i = 0; i <= k; i++) {
                free(T->C[i].a.A);
                free(T->C[i].b.A);
            }
            free(T->C);
            free(T);
            freeP(R);
            freeP(Q);
            return NULL;
        }

        NUMBP* term = MUL_PQ_P(B_shifted, &T->C[k]);
        freeP(B_shifted);

        if (!term) {
            for (int i = 0; i <= k; i++) {
                free(T->C[i].a.A);
                free(T->C[i].b.A);
            }
            free(T->C);
            free(T);
            freeP(R);
            freeP(Q);
            return NULL;
        }

        /* Обновляем остаток: R = R - term */
        NUMBP* newR = SUB_PP_P(R, term);
        freeP(term);

        if (!newR) {
            for (int i = 0; i <= k; i++) {
                free(T->C[i].a.A);
                free(T->C[i].b.A);
            }
            free(T->C);
            free(T);
            freeP(R);
            freeP(Q);
            return NULL;
        }

        freeP(R);
        R = newR;

        /* Добавляем одночлен к частному: Q = Q + T */
        NUMBP* newQ = ADD_PP_P(Q, T);

        for (int i = 0; i <= k; i++) {
            free(T->C[i].a.A);
            free(T->C[i].b.A);
        }
        free(T->C);
        free(T);

        if (!newQ) {
            freeP(R);
            freeP(Q);
            return NULL;
        }

        freeP(Q);
        Q = newQ;
    }

    freeP(R);
    return Q;
}