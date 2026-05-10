#include "../include_DM.h"

/*
  Автор: Нигай Борис
  Группа: 5388
*/

/*
  isZeroQ

  Вспомогательная функция: проверяет, равен ли рациональный коэффициент нулю.
  Ноль — это дробь с числителем, у которого все цифры равны нулю.

  Параметры:
    1) NUMBQ* q — указатель на рациональное число

  Функция возвращает 1 (ноль) или 0 (не ноль)
*/
static int isZeroQ(NUMBQ* q) {
    if (q == NULL) return 1;
    /* Числитель — NUMBZ; число равно нулю, если все цифры равны 0 */
    for (int i = 0; i <= q->a.n; i++) {
        if (q->a.A[i] != 0) return 0;
    }
    return 1;
}

/*
  trimDegree

  Вспомогательная функция: уменьшает степень многочлена, убирая ведущие
  нулевые коэффициенты. Степень не опускается ниже 0 (нулевой многочлен
  представляется с m = 0 и нулевым коэффициентом).

  Параметры:
    1) NUMBP* P — указатель на многочлен, у которого нужно скорректировать степень

  Функция ничего не возвращает (изменяет P->m на месте).
*/
static void trimDegree(NUMBP* P) {
    while (P->m > 0 && isZeroQ(&P->C[P->m])) {
        P->m--;
    }
}

/*
  SUB_PP_P

  Вычитание многочленов: вычисляет разность A - B.

  Алгоритм:
    1) Проверяем аргументы на NULL.
    2) Степень результата = max(A->m, B->m).
    3) Для каждой позиции i от 0 до maxDeg:
         - берём коэффициент A->C[i] (или ноль, если i > A->m)
         - вычитаем коэффициент B->C[i] (или ноль, если i > B->m)
         - сохраняем результат SUB_QQ_Q в C->C[i]
    4) Убираем ведущие нули (trimDegree).

  Параметры:
    1) NUMBP* A — указатель на первый многочлен (уменьшаемое)
    2) NUMBP* B — указатель на второй многочлен (вычитаемое)

  Функция возвращает NUMBP* — указатель на новый многочлен (результат A - B),
  или NULL при ошибке.
*/
NUMBP* SUB_PP_P(NUMBP* A, NUMBP* B) {
    if (A == NULL || B == NULL) return NULL;

    int maxDeg = (A->m > B->m) ? A->m : B->m;

    /* Выделяем память под результирующий многочлен */
    NUMBP* result = (NUMBP*)malloc(sizeof(NUMBP));
    if (result == NULL) return NULL;

    result->m = maxDeg;
    result->C = (NUMBQ*)malloc((maxDeg + 1) * sizeof(NUMBQ));
    if (result->C == NULL) {
        free(result);
        return NULL;
    }

    /* Для коэффициентов, которых нет в A или B, нужен ноль — создаём шаблон */
    /* Нулевая дробь: числитель 0/1, знак 0, 1 цифра */
    NUMBQ zeroQ;
    zeroQ.a.b = 0;
    zeroQ.a.n = 0;
    zeroQ.a.A = (int*)calloc(1, sizeof(int)); /* A[0] = 0 */
    zeroQ.b.n = 0;
    zeroQ.b.A = (int*)malloc(sizeof(int));

    if (zeroQ.a.A == NULL || zeroQ.b.A == NULL) {
        free(zeroQ.a.A);
        free(zeroQ.b.A);
        free(result->C);
        free(result);
        return NULL;
    }
    zeroQ.b.A[0] = 1; /* знаменатель = 1 */

    for (int i = 0; i <= maxDeg; i++) {
        NUMBQ* coeffA = (i <= A->m) ? &A->C[i] : &zeroQ;
        NUMBQ* coeffB = (i <= B->m) ? &B->C[i] : &zeroQ;

        NUMBQ* diff = SUB_QQ_Q(coeffA, coeffB);
        if (diff == NULL) {
            /* Освобождаем уже выделенные коэффициенты */
            for (int j = 0; j < i; j++) {
                free(result->C[j].a.A);
                free(result->C[j].b.A);
            }
            free(zeroQ.a.A);
            free(zeroQ.b.A);
            free(result->C);
            free(result);
            return NULL;
        }

        /* Копируем результат в массив коэффициентов */
        result->C[i] = *diff;
        free(diff); /* освобождаем оболочку, данные скопированы */
    }

    free(zeroQ.a.A);
    free(zeroQ.b.A);

    /* Убираем ведущие нулевые коэффициенты */
    trimDegree(result);

    return result;
}
