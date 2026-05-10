/*
  Автор: Семенов Максим
  Группа: 5388
*/
/*
    MOD_PP_P – остаток от деления многочлена на многочлен.

    Выполняет деление с остатком двух многочленов, возвращает остаток.
    Коэффициенты хранятся от младшей степени к старшей (C[0] – свободный член).

    Параметры:
        1) const NUMBP* A – делимое (многочлен)
        2) const NUMBP* B – делитель (ненулевой многочлен)

    Возвращает: NUMBP* – остаток R = A mod B, или NULL при ошибке

    Автор: Семенов Максим
    Группа: 5388
*/
#include "../include_DM.h"

NUMBP* MOD_PP_P(const NUMBP* A, const NUMBP* B) {
    if (!A || !B) return NULL;

    NUMBP* Q = DIV_PP_P(A, B);
    if (!Q) return NULL;

    NUMBP* S = MUL_PP_P(Q, B);
    if (!S) { freeP(Q); return NULL; }

    NUMBP* R = SUB_PP_P(A, S);

    freeP(Q);
    freeP(S);
    return R;
}
