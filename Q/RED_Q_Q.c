#include "../include_DM.h"


/*
  Автор: Александров Ярослав
  Группа: 5388
*/
/*
  RED_Q_Q

  Алгоритм:
    1) Берём |числитель| через ABS_Z_N.
    2) Вычисляем НОД(|числитель|, знаменатель) через GCF_NN_N.
    3) Делим числитель на НОД через DIV_ZZ_Z.
    4) Делим знаменатель на НОД через DIV_NN_N.

  Параметры:
    1) NUMBQ* a - рациональное число

  Возвращает указатель на новое NUMBQ — сокращённая дробь
*/
NUMBQ* RED_Q_Q(NUMBQ* a) {
    if (!a || !a->a.A || !a->b.A || a->b.n <= 0) {
        return NULL;
    }
    
    if (a->b.n == 1 && a->b.A[0] == 0) {
        return NULL;
    }
    
    NUMBQ* result = (NUMBQ*)malloc(sizeof(NUMBQ));
    if (!result) return NULL;

    /* если числитель ноль — возвращаем 0/1 */
    if (a->a.n == 1 && a->a.A[0] == 0) {
        result->a.b = 0;
        result->a.n = 1;
        result->a.A = (int*)calloc(1, sizeof(int));
        result->b.n = 1;
        result->b.A = (int*)calloc(1, sizeof(int));
        if (!result->a.A || !result->b.A) {
            if (result->a.A) free(result->a.A);
            if (result->b.A) free(result->b.A);
            free(result);
            return NULL;
        }
        result->b.A[0] = 1;
        return result;
    }

    NUMBZ* absNum = ABS_Z_Z(&a->a);
    if (!absNum) {
        free(result);
        return NULL;
    }
    
    NUMBN* absNumN = TRANS_Z_N(absNum);
    if (!absNumN) {
        free(absNum->A); free(absNum);
        free(result);
        return NULL;
    }
    
    NUMBN* gcd = GCF_NN_N(absNumN, &a->b);
    if (!gcd) {
        free(absNumN->A); free(absNumN);
        free(absNum->A); free(absNum);
        free(result);
        return NULL;
    }
    
    free(absNumN->A); free(absNumN);
    free(absNum->A); free(absNum);

    /* числитель / НОД — используем DIV_ZZ_Z, передавая gcd как целое */
    NUMBZ gcdAsZ;
    gcdAsZ.b = 0;
    gcdAsZ.n = gcd->n;
    gcdAsZ.A = gcd->A;

    NUMBZ* newNum = DIV_ZZ_Z(&a->a, &gcdAsZ);
    if (!newNum) {
        free(gcd->A); free(gcd);
        free(result);
        return NULL;
    }
    
    NUMBN* newDen = DIV_NN_N(&a->b, gcd);
    free(gcd->A); free(gcd);
    
    if (!newDen) {
        free(newNum->A); free(newNum);
        free(result);
        return NULL;
    }

    result->a = *newNum;
    free(newNum);
    result->b = *newDen;
    free(newDen);

    return result;
}
