#include "../include_DM.h"

/*
  Автор: Ефанов Денис
  Группа: 5388
*/

/*
  DIV_ZZ_Z

  Частное от деления целого на целое (делитель отличен от нуля).

  Реализует математическое деление с округлением в сторону минус бесконечности
  (floor division):
    - Знаки a и b совпадают  => частное неотрицательное.
    - Знаки различны, деление нацело => частное отрицательное.
    - Знаки различны, остаток ненулевой => частное отрицательное,
      |частное| = ⌊|a|/|b|⌋ + 1  (т.е. ADD_1N_N применяется к модулю).

  Параметры:
    1) NUMBZ* a — делимое (целое число)
    2) NUMBZ* b — делитель (целое число, отличное от нуля)

  Возвращает: NUMBZ* — частное a / b, или NULL при ошибке входных данных.
*/
NUMBZ* DIV_ZZ_Z(NUMBZ* a, NUMBZ* b)
{
    if (a == NULL || b == NULL)
        return NULL;

    /* Получаем модули |a| и |b| */
    NUMBZ* absA_z = ABS_Z_Z(a);
    NUMBZ* absB_z = ABS_Z_Z(b);
    if (absA_z == NULL || absB_z == NULL)
    {
        if (absA_z) { free(absA_z->A); free(absA_z); }
        if (absB_z) { free(absB_z->A); free(absB_z); }
        return NULL;
    }

    NUMBN* absA = TRANS_Z_N(absA_z);
    NUMBN* absB = TRANS_Z_N(absB_z);
    
    free(absA_z->A); free(absA_z);
    free(absB_z->A); free(absB_z);
    
    if (absA == NULL || absB == NULL)
    {
        if (absA) { free(absA->A); free(absA); }
        if (absB) { free(absB->A); free(absB); }
        return NULL;
    }

    /* Натуральное частное q = ⌊|a| / |b|⌋ */
    NUMBN* quotient = DIV_NN_N(absA, absB);
    if (quotient == NULL)
    {
        free(absA->A); free(absA);
        free(absB->A); free(absB);
        return NULL;
    }

    /*
      Знаки операндов.
      POZ_Z_D возвращает: 2 — положительное, 0 — ноль, 1 — отрицательное.
    */
    int signA = POZ_Z_D(a);
    int signB = POZ_Z_D(b);
    int differentSigns = (signA == 1 && signB == 2) ||
                         (signA == 2 && signB == 1);

    /*
      Корректировка: при разных знаках и ненулевом остатке
      увеличиваем модуль частного на 1.
    */
    if (differentSigns)
    {
        NUMBN* remainder = MOD_NN_N(absA, absB);
        if (remainder == NULL)
        {
            free(quotient->A); free(quotient);
            free(absA->A); free(absA);
            free(absB->A); free(absB);
            return NULL;
        }
        int hasRemainder = !(remainder->n == 1 && remainder->A[0] == 0);
        free(remainder->A); free(remainder);
        
        if (hasRemainder)
        {
            NUMBN* corrected = ADD_1N_N(quotient);
            free(quotient->A);
            free(quotient);
            if (corrected == NULL)
            {
                free(absA->A); free(absA);
                free(absB->A); free(absB);
                return NULL;
            }
            quotient = corrected;
        }
    }

    /* Формируем результат NUMBZ */
    NUMBZ* result = (NUMBZ*)malloc(sizeof(NUMBZ));
    if (result == NULL)
    {
        free(quotient->A); free(quotient);
        free(absA->A); free(absA);
        free(absB->A); free(absB);
        return NULL;
    }

    result->n = quotient->n;
    result->A = (int*)malloc(quotient->n * sizeof(int));
    if (result->A == NULL)
    {
        free(result);
        free(quotient->A); free(quotient);
        free(absA->A); free(absA);
        free(absB->A); free(absB);
        return NULL;
    }

    memcpy(result->A, quotient->A, quotient->n * sizeof(int));

    /* Знак: 0 — неотрицательное, 1 — отрицательное */
    int isZero = (quotient->n == 1 && quotient->A[0] == 0);
    if (isZero)
        result->b = 0;
    else if (differentSigns)
        result->b = 1;
    else
        result->b = 0;

    free(quotient->A); free(quotient);
    free(absA->A); free(absA);
    free(absB->A); free(absB);

    return result;
}
