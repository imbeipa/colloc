#include "../include_DM.h"

/*
  Автор: Александров Ярослав
  Группа: 5388
*/

/*
  Примечание по структуре NUMBQ:
    - a — числитель (NUMBZ по значению): знак в поле a.b, цифры в a.A[0..n-1]
    - b — знаменатель (NUMBN по значению): всегда > 0, цифры в b.A[0..n-1]
*/

/*
  ADD_QQ_Q

  Алгоритм:
    1) lcm = НОК(b1, b2)
    2) числитель = a1 * (lcm / b1) + a2 * (lcm / b2)
    3) знаменатель = lcm
    4) сокращаем результат через RED_Q_Q

  Параметры:
    1) NUMBQ* first - первое слагаемое
    2) NUMBQ* second - второе слагаемое

  Возвращает указатель на новое NUMBQ = first + second (сокращённая форма), или NULL при ошибке
*/
NUMBQ* ADD_QQ_Q(NUMBQ* first, NUMBQ* second) {
    if (!first || !second || !first->a.A || !second->a.A || 
        !first->b.A || !second->b.A || first->b.n <= 0 || second->b.n <= 0) {
        return NULL;
    }
    
    /* НОК знаменателей */
    NUMBN* lcm = LCM_NN_N(&first->b, &second->b);
    if (!lcm) return NULL;
    
    /* lcm / b1 и lcm / b2 */
    NUMBN* factor1 = DIV_NN_N(lcm, &first->b);
    NUMBN* factor2 = DIV_NN_N(lcm, &second->b);
    
    if (!factor1 || !factor2) {
        if (factor1) { free(factor1->A); free(factor1); }
        if (factor2) { free(factor2->A); free(factor2); }
        free(lcm->A); free(lcm);
        return NULL;
    }
    
    /* Преобразуем в NUMBZ для умножения */
    NUMBZ* factor1_z = TRANS_Z_N(factor1);
    NUMBZ* factor2_z = TRANS_Z_N(factor2);
    
    free(factor1->A); free(factor1);
    free(factor2->A); free(factor2);
    
    if (!factor1_z || !factor2_z) {
        if (factor1_z) { free(factor1_z->A); free(factor1_z); }
        if (factor2_z) { free(factor2_z->A); free(factor2_z); }
        free(lcm->A); free(lcm);
        return NULL;
    }
    
    /* a1 * (lcm/b1) и a2 * (lcm/b2) */
    NUMBZ* term1 = MUL_ZZ_Z(&first->a, factor1_z);
    NUMBZ* term2 = MUL_ZZ_Z(&second->a, factor2_z);
    
    free(factor1_z->A); free(factor1_z);
    free(factor2_z->A); free(factor2_z);
    
    if (!term1 || !term2) {
        if (term1) { free(term1->A); free(term1); }
        if (term2) { free(term2->A); free(term2); }
        free(lcm->A); free(lcm);
        return NULL;
    }
    
    /* Сумма числителей */
    NUMBZ* numerator = ADD_ZZ_Z(term1, term2);
    
    free(term1->A); free(term1);
    free(term2->A); free(term2);
    
    if (!numerator) {
        free(lcm->A); free(lcm);
        return NULL;
    }
    
    /* Собираем дробь */
    NUMBQ rawFraction;
    rawFraction.a = *numerator;
    free(numerator);
    rawFraction.b = *lcm;
    free(lcm);
    
    /* Сокращаем */
    NUMBQ* result = RED_Q_Q(&rawFraction);
    
    if (!result) {
        free(rawFraction.a.A);
        free(rawFraction.b.A);
        return NULL;
    }
    
    return result;
}
