/*
   MUL_NN_N
 
   Умножение двух натуральных чисел
 
   Параметры:
   1) NUMBN* a - Первое число
   2) NUMBN* b - Второе число
 
   Функция возвращает NUMBN* - результат умножения, или NULL при ошибке
*/

#include "../include_DM.h"

NUMBN* MUL_NN_N(NUMBN* a, NUMBN* b) {
    // Проверка входных данных
    if (!a || !b || !a->A || !b->A || a->n <= 0 || b->n <= 0) {
        return NULL;
    }
    
    // Создаём результат (начинаем с нуля)
    NUMBN* result = (NUMBN*)malloc(sizeof(NUMBN));
    if (!result) return NULL;
    
    result->n = 1;
    result->A = (int*)calloc(1, sizeof(int));
    if (!result->A) {
        free(result);
        return NULL;
    }
    result->A[0] = 0;
    
    // Умножение: a * b = sum(b * a[i] * 10^(n-i-1))
    for (int i = a->n - 1; i >= 0; i--) {
        // Умножаем b на цифру a[i]
        NUMBN* temp = MUL_ND_N(b, a->A[i]);
        if (!temp) {
            free(result->A);
            free(result);
            return NULL;
        }
        
        // Сдвигаем на позицию (умножаем на 10^(n-i-1))
        int shift = a->n - i - 1;
        NUMBN* shifted = MUL_Nk_N(temp, shift);
        free(temp->A);
        free(temp);
        
        if (!shifted) {
            free(result->A);
            free(result);
            return NULL;
        }
        
        // Складываем с результатом
        NUMBN* new_result = ADD_NN_N(result, shifted);
        free(result->A);
        free(result);
        free(shifted->A);
        free(shifted);
        
        if (!new_result) {
            return NULL;
        }
        
        result = new_result;
    }
    
    // Удаляем ведущие нули
    int new_n = result->n;
    while (new_n > 1 && result->A[new_n - 1] == 0) {
        new_n--;
    }
    
    if (new_n != result->n) {
        int* tmp = (int*)realloc(result->A, new_n * sizeof(int));
        if (!tmp) {
            free(result->A);
            free(result);
            return NULL;
        }
        result->A = tmp;
        result->n = new_n;
    }
    
    return result;
}
