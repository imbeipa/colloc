#include "menu.h"
#include "include_DM.h"
#include <ctype.h>
#include <limits.h>
#include <errno.h>

// ========== Функции освобождения памяти ==========
void freeNUMBN(NUMBN* num) {
    if (num) {
        if (num->A) {
            free(num->A);
            num->A = NULL;
        }
        num->n = 0;
        free(num);
    }
}

void freeNUMBZ(NUMBZ* num) {
    if (num) {
        if (num->A) {
            free(num->A);
            num->A = NULL;
        }
        num->n = 0;
        num->b = 0;
        free(num);
    }
}

void freeNUMBQ(NUMBQ* num) {
    if (num) {
        if (num->a.A) {
            free(num->a.A);
            num->a.A = NULL;
        }
        if (num->b.A) {
            free(num->b.A);
            num->b.A = NULL;
        }
        num->a.n = 0;
        num->a.b = 0;
        num->b.n = 0;
        free(num);
    }
}

void freeNUMBP(NUMBP* poly) {
    if (poly) {
        if (poly->C) {
            for (int i = 0; i <= poly->m; i++) {
                if (poly->C[i].a.A) {
                    free(poly->C[i].a.A);
                    poly->C[i].a.A = NULL;
                }
                if (poly->C[i].b.A) {
                    free(poly->C[i].b.A);
                    poly->C[i].b.A = NULL;
                }
            }
            free(poly->C);
            poly->C = NULL;
        }
        poly->m = -1;
        free(poly);
    }
}

// ========== Функции проверки ошибок ==========
int isErrorN(NUMBN* num) {
    return (num == NULL);
}

int isErrorZ(NUMBZ* num) {
    return (num == NULL);
}

int isErrorQ(NUMBQ* num) {
    if (num == NULL) return 1;
    return (isErrorZ(&num->a) || isErrorN(&num->b));
}

int isErrorP(NUMBP* poly) {
    return (poly == NULL);
}

int isZeroN(NUMBN* num) {
    if (num == NULL || num->A == NULL || num->n <= 0) {
        return 1;
    }
    return (num->n == 1 && num->A[0] == 0);
}

int isZeroBZ(NUMBZ* num) {
    if (num == NULL || num->A == NULL || num->n <= 0) {
        return 1;
    }
    return (num->n == 1 && num->A[0] == 0);
}

// ========== Вспомогательные функции ввода ==========
static int* inputString(int* len) { ... }
static NUMBZ* inputZString(const char* prompt) { ... }

static int* inputString(int* len) {
    int err = 0;
    char* arr = NULL;
    char* temp_arr = NULL;
    char ch;
    int* numb = NULL;
    *len = 0;
    
    printf(": ");
    
    do {
        err = 0;
        scanf(" %c", &ch);
        
        if (*len == 0) {
            arr = (char*)malloc(sizeof(char));
            if (!arr) {
                printf("ОШИБКА: не хватает памяти\n");
                return NULL;
            }
        } else {
            temp_arr = (char*)realloc(arr, (*len + 1) * sizeof(char));
            if (!temp_arr) {
                printf("ОШИБКА: не хватает памяти\n");
                free(arr);
                return NULL;
            }
            arr = temp_arr;
        }
        
        if (*len == 0 && ch == '\n') {
            printf("ОШИБКА: пустой ввод\n");
            free(arr);
            return NULL;
        }
        
        if (ch >= '0' && ch <= '9') {
            arr[*len] = ch;
            (*len)++;
        } else if (ch != '\n') {
            printf("ОШИБКА: введите только цифры\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
            free(arr);
            return NULL;
        }
    } while (ch != '\n');
    
    if (*len == 0) {
        free(arr);
        return NULL;
    }
    
    int start = 0;
    while (start < *len - 1 && arr[start] == '0') {
        start++;
    }
    
    *len = *len - start;
    numb = (int*)malloc((*len) * sizeof(int));
    if (!numb) {
        printf("ОШИБКА: не хватает памяти\n");
        free(arr);
        return NULL;
    }
    
    for (int i = 0; i < *len; i++) {
        numb[i] = arr[*len - 1 - i + start] - '0';
    }
    
    free(arr);
    return numb;
}

/* 
 * Функция для ввода целого числа (допускается +число или -число)
 * Возвращает указатель на NUMBZ или завершает программу при ошибке
 */
static NUMBZ* inputZString(const char* prompt) {
    printf("%s", prompt);
    
    char ch;
    int sign = 0;  // 0 - плюс, 1 - минус
    int has_digit = 0;
    char* arr = NULL;
    char* temp_arr = NULL;
    int len = 0;
    int* digits = NULL;
    
    // Пропускаем пробелы в начале
    do {
        scanf("%c", &ch);
    } while (ch == ' ' || ch == '\t');
    
    // Обработка знака
    if (ch == '+') {
        sign = 0;
        scanf("%c", &ch);
    } else if (ch == '-') {
        sign = 1;
        scanf("%c", &ch);
    }
    
    // Считываем цифры
    while (ch >= '0' && ch <= '9') {
        has_digit = 1;
        temp_arr = (char*)realloc(arr, (len + 1) * sizeof(char));
        if (!temp_arr) {
            printf("ОШИБКА: не хватает памяти\n");
            free(arr);
            exit(1);
        }
        arr = temp_arr;
        arr[len] = ch;
        len++;
        scanf("%c", &ch);
    }
    
    if (!has_digit) {
        printf("ОШИБКА: введите число (цифры после знака)\n");
        free(arr);
        exit(1);
    }
    
    if (ch != '\n') {
        printf("ОШИБКА: неверный формат числа\n");
        free(arr);
        while ((ch = getchar()) != '\n' && ch != EOF);
        exit(1);
    }
    
    // Удаляем ведущие нули
    int start = 0;
    while (start < len - 1 && arr[start] == '0') {
        start++;
    }
    
    len = len - start;
    
    if (len == 1 && arr[start] == '0') {
        sign = 0;  // ноль всегда с плюсом
    }
    
    digits = (int*)malloc(len * sizeof(int));
    if (!digits) {
        printf("ОШИБКА: не хватает памяти\n");
        free(arr);
        exit(1);
    }
    
    for (int i = 0; i < len; i++) {
        digits[i] = arr[len - 1 - i + start] - '0';
    }
    
    free(arr);
    
    NUMBZ* result = (NUMBZ*)malloc(sizeof(NUMBZ));
    if (!result) {
        printf("ОШИБКА: не хватает памяти\n");
        free(digits);
        exit(1);
    }
    
    result->b = sign;
    result->n = len;
    result->A = digits;
    
    return result;
}


// ========== Функции ввода ==========
NUMBN* inputN(const char* prompt) {
    printf("%s", prompt);
    int len = 0;
    int* digits = inputString(&len);
    
    if (digits == NULL || len == 0) {
        printf("ОШИБКА: некорректный ввод натурального числа\n");
        exit(1);
    }
    
    NUMBN* result = (NUMBN*)malloc(sizeof(NUMBN));
    if (!result) {
        printf("ОШИБКА: не хватает памяти\n");
        free(digits);
        exit(1);
    }
    
    result->n = len;
    result->A = digits;
    return result;
}

NUMBZ* inputZ(const char* prompt) {
    return inputZString(prompt);
}

NUMBQ* inputQ(const char* prompt) {
    printf("%s", prompt);
    
    char ch;
    char* numerator_str = NULL;
    char* denominator_str = NULL;
    int numerator_len = 0;
    int denominator_len = 0;
    int has_slash = 0;
    int sign = 0;
    
    do {
        scanf("%c", &ch);
    } while (ch == ' ' || ch == '\t');
    
    if (ch == '+') {
        sign = 0;
        scanf("%c", &ch);
    } else if (ch == '-') {
        sign = 1;
        scanf("%c", &ch);
    }
    
    // Считываем числитель (цифры)
    while (ch >= '0' && ch <= '9') {
        char* temp = (char*)realloc(numerator_str, (numerator_len + 1) * sizeof(char));
        if (!temp) {
            printf("ОШИБКА: не хватает памяти\n");
            free(numerator_str);
            exit(1);
        }
        numerator_str = temp;
        numerator_str[numerator_len] = ch;
        numerator_len++;
        scanf("%c", &ch);
    }
    
    // Проверка на наличие дроби
    if (ch == '/') {
        has_slash = 1;
        scanf("%c", &ch);
        // Пропускаем пробелы после /
        while (ch == ' ' || ch == '\t') {
            scanf("%c", &ch);
        }
        // Считываем знаменатель
        while (ch >= '0' && ch <= '9') {
            char* temp = (char*)realloc(denominator_str, (denominator_len + 1) * sizeof(char));
            if (!temp) {
                printf("ОШИБКА: не хватает памяти\n");
                free(numerator_str);
                free(denominator_str);
                exit(1);
            }
            denominator_str = temp;
            denominator_str[denominator_len] = ch;
            denominator_len++;
            scanf("%c", &ch);
        }
    }
    
    // Проверка конца строки
    if (ch != '\n') {
        printf("ОШИБКА: неверный формат дроби\n");
        free(numerator_str);
        free(denominator_str);
        while ((ch = getchar()) != '\n' && ch != EOF);
        exit(1);
    }
    
    // Проверка: числитель не пустой
    if (numerator_len == 0) {
        printf("ОШИБКА: дробь не может быть без числителя\n");
        free(numerator_str);
        free(denominator_str);
        exit(1);
    }
    
    // Если нет знаменателя, знаменатель = 1
    if (!has_slash) {
        denominator_len = 1;
        denominator_str = (char*)malloc(sizeof(char));
        if (!denominator_str) {
            printf("ОШИБКА: не хватает памяти\n");
            free(numerator_str);
            exit(1);
        }
        denominator_str[0] = '1';
    }
    
    // Проверка: знаменатель не должен быть нулём
    if (denominator_len == 1 && denominator_str[0] == '0') {
        printf("ОШИБКА: деление на ноль (знаменатель не может быть 0)\n");
        free(numerator_str);
        free(denominator_str);
        exit(1);
    }
    
    // Удаляем ведущие нули у числителя
    int num_start = 0;
    while (num_start < numerator_len - 1 && numerator_str[num_start] == '0') {
        num_start++;
    }
    numerator_len = numerator_len - num_start;
    
    // Удаляем ведущие нули у знаменателя
    int den_start = 0;
    while (den_start < denominator_len - 1 && denominator_str[den_start] == '0') {
        den_start++;
    }
    denominator_len = denominator_len - den_start;
    
    // Создаём NUMBZ для числителя
    NUMBZ* num_z = (NUMBZ*)malloc(sizeof(NUMBZ));
    if (!num_z) {
        printf("ОШИБКА: не хватает памяти\n");
        free(numerator_str);
        free(denominator_str);
        exit(1);
    }
    
    int* num_digits = (int*)malloc(numerator_len * sizeof(int));
    if (!num_digits) {
        printf("ОШИБКА: не хватает памяти\n");
        free(num_z);
        free(numerator_str);
        free(denominator_str);
        exit(1);
    }
    
    for (int i = 0; i < numerator_len; i++) {
        num_digits[i] = numerator_str[numerator_len - 1 - i + num_start] - '0';
    }
    
    // Если числитель = 0, знак не важен
    int is_zero = (numerator_len == 1 && num_digits[0] == 0);
    
    num_z->b = is_zero ? 0 : sign;
    num_z->n = numerator_len;
    num_z->A = num_digits;
    
    // Создаём NUMBN для знаменателя
    NUMBN* den_n = (NUMBN*)malloc(sizeof(NUMBN));
    if (!den_n) {
        printf("ОШИБКА: не хватает памяти\n");
        free(num_z->A);
        free(num_z);
        free(numerator_str);
        free(denominator_str);
        exit(1);
    }
    
    int* den_digits = (int*)malloc(denominator_len * sizeof(int));
    if (!den_digits) {
        printf("ОШИБКА: не хватает памяти\n");
        free(den_n);
        free(num_z->A);
        free(num_z);
        free(numerator_str);
        free(denominator_str);
        exit(1);
    }
    
    for (int i = 0; i < denominator_len; i++) {
        den_digits[i] = denominator_str[denominator_len - 1 - i + den_start] - '0';
    }
    
    den_n->n = denominator_len;
    den_n->A = den_digits;
    
    // Создаём результат
    NUMBQ* result = (NUMBQ*)malloc(sizeof(NUMBQ));
    if (!result) {
        printf("ОШИБКА: не хватает памяти\n");
        free(den_n->A);
        free(den_n);
        free(num_z->A);
        free(num_z);
        free(numerator_str);
        free(denominator_str);
        exit(1);
    }
    
    result->a = *num_z;
    result->b = *den_n;
    
    free(num_z);
    free(den_n);
    free(numerator_str);
    free(denominator_str);
    
    return result;
}

NUMBP* inputP(const char* prompt) {
    printf("%s\n", prompt);
    printf("Введите степень многочлена: ");
    
    int degree;
    if (scanf("%d", &degree) != 1) {
        printf("ОШИБКА: степень должна быть целым неотрицательным числом\n");
        exit(1);
    }
    
    // Очистка буфера
    while (getchar() != '\n');
    
    if (degree < 0) {
        printf("ОШИБКА: степень многочлена не может быть отрицательной\n");
        exit(1);
    }
    
    NUMBP* result = (NUMBP*)malloc(sizeof(NUMBP));
    if (!result) {
        printf("ОШИБКА: не хватает памяти\n");
        exit(1);
    }
    
    result->m = degree;
    result->C = (NUMBQ*)malloc((degree + 1) * sizeof(NUMBQ));
    if (!result->C) {
        printf("ОШИБКА: не хватает памяти\n");
        free(result);
        exit(1);
    }
    
    printf("Введите коэффициенты (от старшей степени к младшей):\n");
    for (int i = degree; i >= 0; i--) {
        char coef_prompt[100];
        snprintf(coef_prompt, sizeof(coef_prompt), "  Коэффициент при x^%d", i);
        
        NUMBQ* coef = inputQ(coef_prompt);
        if (isErrorQ(coef)) {
            printf("ОШИБКА: некорректный коэффициент\n");
            // Освобождаем уже введённые коэффициенты
            for (int j = degree; j > i; j--) {
                free(result->C[j].a.A);
                free(result->C[j].b.A);
            }
            free(result->C);
            free(result);
            exit(1);
        }
        result->C[i] = *coef;
        free(coef);
    }
    
    // Удаляем ведущие нулевые коэффициенты
    while (result->m > 0) {
        int is_zero_coef = (result->C[result->m].a.n == 1 && 
                            result->C[result->m].a.A[0] == 0);
        if (is_zero_coef) {
            free(result->C[result->m].a.A);
            free(result->C[result->m].b.A);
            result->m--;
        } else {
            break;
        }
    }
    
    return result;
}

// ========== Функции вывода ==========
void printN(NUMBN* num) {
    if (num == NULL || num->A == NULL || num->n <= 0) {
        printf("ошибка: некорректные данные натурального числа");
        return;
    }
    
    // Цифры хранятся от младшего разряда к старшему
    // Для вывода идём с конца массива
    for (int i = num->n - 1; i >= 0; i--) {
        printf("%d", num->A[i]);
    }
}

void printZ(NUMBZ* num) {
    if (num == NULL || num->A == NULL || num->n <= 0) {
        printf("ошибка: некорректные данные целого числа");
        return;
    }
    
    // Проверка на ноль
    if (num->n == 1 && num->A[0] == 0) {
        printf("0");
        return;
    }
    
    // Вывод знака
    if (num->b == 1) {
        printf("-");
    }
    
    // Вывод цифр
    for (int i = num->n - 1; i >= 0; i--) {
        printf("%d", num->A[i]);
    }
}

void printQ(NUMBQ* num) {
    if (num == NULL) {
        printf("ошибка: нулевой указатель на рациональное число");
        return;
    }
    
    // Проверка на ошибки внутри
    if (num->a.A == NULL || num->b.A == NULL || num->b.n <= 0) {
        printf("ошибка: некорректные данные рационального числа");
        return;
    }
    
    // Проверка на ноль
    int is_zero = (num->a.n == 1 && num->a.A[0] == 0);
    if (is_zero) {
        printf("0");
        return;
    }
    
    // Вывод числителя (как целое число)
    printZ(&num->a);
    
    // Вывод знаменателя, если он не равен 1
    int is_denom_one = (num->b.n == 1 && num->b.A[0] == 1);
    if (!is_denom_one) {
        printf("/");
        printN(&num->b);
    }
}

void printP(NUMBP* poly) {
    if (poly == NULL || poly->C == NULL || poly->m < 0) {
        printf("ошибка: некорректные данные многочлена");
        return;
    }
    
    int first = 1;  // флаг первого члена (для управления знаками)
    
    for (int i = poly->m; i >= 0; i--) {
        NUMBQ* coeff = &poly->C[i];
        
        // Проверка на некорректный коэффициент
        if (coeff->a.A == NULL || coeff->b.A == NULL) {
            printf("ошибка: некорректные данные коэффициента многочлена");
            return;
        }
        
        // Проверка, что коэффициент не ноль
        int is_zero = (coeff->a.n == 1 && coeff->a.A[0] == 0);
        if (is_zero) {
            continue;  // пропускаем нулевые коэффициенты
        }
        
        // Определяем знак коэффициента
        int is_negative = (coeff->a.b == 1 && !(coeff->a.n == 1 && coeff->a.A[0] == 0));
        
        // Вывод знака
        if (first) {
            if (is_negative) {
                printf("-");
            }
            first = 0;
        } else {
            printf(is_negative ? " - " : " + ");
        }
        
        // Получаем абсолютную величину коэффициента для вывода
        NUMBZ abs_coeff;
        abs_coeff.b = 0;  // делаем положительным
        abs_coeff.n = coeff->a.n;
        abs_coeff.A = coeff->a.A;  // используем существующий массив (не копируем)
        
        // Проверка: коэффициент = 1 или -1
        int is_one = (coeff->a.n == 1 && coeff->a.A[0] == 1);
        
        // Вывод в зависимости от степени
        if (i == 0) {
            // Степень 0: выводим только число
            printZ(&abs_coeff);
        } else if (i == 1) {
            // Степень 1: выводим x (с коэффициентом, если не 1)
            if (is_one) {
                printf("x");
            } else {
                printZ(&abs_coeff);
                printf("x");
            }
        } else {
            // Степень > 1
            if (is_one) {
                printf("x^%d", i);
            } else {
                printZ(&abs_coeff);
                printf("x^%d", i);
            }
        }
    }
    
    if (first) {
        printf("0");
    }
}

// ========== Меню для натуральных чисел ==========
/*
============================================================================
                    МЕНЮ ДЛЯ НАТУРАЛЬНЫХ ЧИСЕЛ (N)
============================================================================
*/

void menuN(void) {
    printf("\n========== НАТУРАЛЬНЫЕ ЧИСЛА ==========\n");
    printf(" 1 - COM_NN_D   (Сравнение)\n");
    printf(" 2 - NZER_N_B   (Проверка на ноль)\n");
    printf(" 3 - ADD_1N_N   (Добавление 1)\n");
    printf(" 4 - ADD_NN_N   (Сложение)\n");
    printf(" 5 - SUB_NN_N   (Вычитание, a >= b)\n");
    printf(" 6 - MUL_ND_N   (Умножение на цифру)\n");
    printf(" 7 - MUL_Nk_N   (Умножение на 10^k)\n");
    printf(" 8 - MUL_NN_N   (Умножение)\n");
    printf(" 9 - SUB_NDN_N  (Вычитание a - b*d, a >= b*d)\n");
    printf("10 - DIV_NN_Dk  (Первая цифра деления)\n");
    printf("11 - DIV_NN_N   (Деление, частное)\n");
    printf("12 - MOD_NN_N   (Деление, остаток)\n");
    printf("13 - GCF_NN_N   (НОД)\n");
    printf("14 - LCM_NN_N   (НОК)\n");
    printf(" 0 - Назад\n");
    printf("> ");
    
    char op;
    scanf(" %c", &op);
    
    switch(op) {
        case '1': {
            NUMBN* a = inputN("Введите первое число");
            NUMBN* b = inputN("Введите второе число");
            
            int cmp = COM_NN_D(a, b);
            if (cmp == -1) {
                printf("ОШИБКА: ошибка при сравнении чисел\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Результат: ");
            if (cmp == 2) printf("первое больше второго\n");
            else if (cmp == 0) printf("числа равны\n");
            else printf("первое меньше второго\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            break;
        }
        
        case '2': {
            NUMBN* a = inputN("Введите число");
            
            int is_not_zero = NZER_N_B(a);
            // NZER_N_B возвращает 0 при нуле или ошибке
            // Мы уже проверили a через inputN, поэтому ошибки быть не должно
            printf("Результат: %s\n", is_not_zero ? "не ноль" : "ноль");
            
            freeNUMBN(a);
            break;
        }
        
        case '3': {
            NUMBN* a = inputN("Введите число");
            
            NUMBN* res = ADD_1N_N(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось добавить 1\n");
                freeNUMBN(a);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(res);
            break;
        }
        
        case '4': {
            NUMBN* a = inputN("Введите первое число");
            NUMBN* b = inputN("Введите второе число");
            
            NUMBN* res = ADD_NN_N(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить сложение\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '5': {
            NUMBN* a = inputN("Введите уменьшаемое");
            NUMBN* b = inputN("Введите вычитаемое");
            
            // Проверка: a >= b
            int cmp = COM_NN_D(a, b);
            if (cmp == -1) {
                printf("ОШИБКА: ошибка при сравнении чисел\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            if (cmp == 1) {
                printf("ОШИБКА: уменьшаемое меньше вычитаемого\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            NUMBN* res = SUB_NN_N(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить вычитание\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '6': {
            NUMBN* a = inputN("Введите число");
            
            int d;
            printf("Введите цифру (0-9): ");
            if (scanf("%d", &d) != 1) {
                printf("ОШИБКА: цифра должна быть целым числом\n");
                freeNUMBN(a);
                exit(1);
            }
            while (getchar() != '\n');
            
            if (d < 0 || d > 9) {
                printf("ОШИБКА: цифра должна быть от 0 до 9\n");
                freeNUMBN(a);
                exit(1);
            }
            
            NUMBN* res = MUL_ND_N(a, d);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить умножение на цифру\n");
                freeNUMBN(a);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(res);
            break;
        }
        
        case '7': {
            NUMBN* a = inputN("Введите число");
            
            int k;
            printf("Введите k (натуральное число, 0,1,2,...): ");
            if (scanf("%d", &k) != 1) {
                printf("ОШИБКА: k должно быть целым неотрицательным числом\n");
                freeNUMBN(a);
                exit(1);
            }
            while (getchar() != '\n');
            
            if (k < 0) {
                printf("ОШИБКА: k не может быть отрицательным\n");
                freeNUMBN(a);
                exit(1);
            }
            
            NUMBN* res = MUL_Nk_N(a, k);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить умножение на 10^k\n");
                freeNUMBN(a);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(res);
            break;
        }
        
        case '8': {
            NUMBN* a = inputN("Введите первый множитель");
            NUMBN* b = inputN("Введите второй множитель");
            
            NUMBN* res = MUL_NN_N(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить умножение\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '9': {
            NUMBN* a = inputN("Введите уменьшаемое (a)");
            NUMBN* b = inputN("Введите число (b)");
            
            int d;
            printf("Введите цифру (0-9): ");
            if (scanf("%d", &d) != 1) {
                printf("ОШИБКА: цифра должна быть целым числом\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            while (getchar() != '\n');
            
            if (d < 0 || d > 9) {
                printf("ОШИБКА: цифра должна быть от 0 до 9\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            // Проверяем предусловие a >= b*d
            NUMBN* bd = MUL_ND_N(b, d);
            if (bd == NULL) {
                printf("ОШИБКА: не удалось вычислить b*d\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            int cmp = COM_NN_D(a, bd);
            int cmp_error = (cmp == -1);
            int cmp_less = (cmp == 1);
            
            freeNUMBN(bd);
            
            if (cmp_error) {
                printf("ОШИБКА: ошибка при сравнении\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            if (cmp_less) {
                printf("ОШИБКА: a < b*d, результат был бы отрицательным\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            NUMBN* res = SUB_NDN_N(a, b, d);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить вычитание a - b*d\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '10': {
            NUMBN* a = inputN("Введите делимое");
            NUMBN* b = inputN("Введите делитель");
            
            // Проверка делителя на ноль
            if (isZeroN(b)) {
                printf("ОШИБКА: деление на ноль\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            // Проверка a >= b
            int cmp = COM_NN_D(a, b);
            if (cmp == -1) {
                printf("ОШИБКА: ошибка при сравнении\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            if (cmp == 1) {
                printf("ОШИБКА: делимое меньше делителя, первая цифра деления не определена\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            int digit = DIV_NN_Dk(a, b);
            if (digit == 0) {
                printf("ОШИБКА: не удалось вычислить первую цифру деления\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Результат (первая цифра частного): %d\n", digit);
            
            freeNUMBN(a);
            freeNUMBN(b);
            break;
        }
        
        case '11': {
            NUMBN* a = inputN("Введите делимое");
            NUMBN* b = inputN("Введите делитель");
            
            if (isZeroN(b)) {
                printf("ОШИБКА: деление на ноль\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            NUMBN* res = DIV_NN_N(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить деление\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Частное: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '12': {
            NUMBN* a = inputN("Введите делимое");
            NUMBN* b = inputN("Введите делитель");
            
            if (isZeroN(b)) {
                printf("ОШИБКА: деление на ноль\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            NUMBN* res = MOD_NN_N(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить остаток\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("Остаток: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '13': {
            NUMBN* a = inputN("Введите первое число");
            NUMBN* b = inputN("Введите второе число");
            
            // Если оба числа нули, НОД не определён
            if (isZeroN(a) && isZeroN(b)) {
                printf("ОШИБКА: НОД(0,0) не определён\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            NUMBN* res = GCF_NN_N(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить НОД\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("НОД: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '14': {
            NUMBN* a = inputN("Введите первое число");
            NUMBN* b = inputN("Введите второе число");
            
            if (isZeroN(a) || isZeroN(b)) {
                printf("Результат (НОК с нулём): 0\n");
                freeNUMBN(a);
                freeNUMBN(b);
                break;
            }
            
            NUMBN* res = LCM_NN_N(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить НОК\n");
                freeNUMBN(a);
                freeNUMBN(b);
                exit(1);
            }
            
            printf("НОК: ");
            printN(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBN(b);
            freeNUMBN(res);
            break;
        }
        
        case '0':
            return;
        
        default:
            printf("ОШИБКА: неверный выбор операции\n");
            exit(1);
    }
}

// ========== Меню для целых чисел ==========
void menuZ(void) {
    printf("\n========== ЦЕЛЫЕ ЧИСЛА ==========\n");
    printf(" 1 - ABS_Z_N   (Абсолютная величина)\n");
    printf(" 2 - POZ_Z_D   (Определение положительности)\n");
    printf(" 3 - MUL_ZM_Z  (Умножение на -1)\n");
    printf(" 4 - TRANS_N_Z (Преобразование натурального в целое)\n");
    printf(" 5 - TRANS_Z_N (Преобразование целого неотрицательного в натуральное)\n");
    printf(" 6 - ADD_ZZ_Z  (Сложение)\n");
    printf(" 7 - SUB_ZZ_Z  (Вычитание)\n");
    printf(" 8 - MUL_ZZ_Z  (Умножение)\n");
    printf(" 9 - DIV_ZZ_Z  (Частное от деления)\n");
    printf("10 - MOD_ZZ_Z  (Остаток от деления)\n");
    printf(" 0 - Назад\n");
    printf("> ");
    
    char op;
    scanf(" %c", &op);
    
    switch(op) {
        case '1': {
            NUMBZ* a = inputZ("Введите целое число");
            
            NUMBZ* res = ABS_Z_Z(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить абсолютную величину\n");
                freeNUMBZ(a);
                exit(1);
            }
            
            printf("Абсолютная величина: ");
            printZ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBZ(res);
            break;
        }
        
        case '2': {
            NUMBZ* a = inputZ("Введите целое число");
            
            int sign = POZ_Z_D(a);
            if (sign == -1) {
                printf("ОШИБКА: ошибка при определении знака числа\n");
                freeNUMBZ(a);
                exit(1);
            }
            
            printf("Результат: ");
            if (sign == 2) printf("положительное\n");
            else if (sign == 0) printf("ноль\n");
            else printf("отрицательное\n");
            
            freeNUMBZ(a);
            break;
        }
        
        case '3': {
            NUMBZ* a = inputZ("Введите целое число");
            
            NUMBZ* res = MUL_ZM_Z(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось умножить на -1\n");
                freeNUMBZ(a);
                exit(1);
            }
            
            printf("Результат: ");
            printZ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBZ(res);
            break;
        }
        
        case '4': {
            NUMBN* a = inputN("Введите натуральное число");
            
            NUMBZ* res = TRANS_N_Z(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось преобразовать в целое\n");
                freeNUMBN(a);
                exit(1);
            }
            
            printf("Результат: ");
            printZ(res);
            printf("\n");
            
            freeNUMBN(a);
            freeNUMBZ(res);
            break;
        }
        
        case '5': {
            NUMBZ* a = inputZ("Введите целое неотрицательное число");
            
            // Проверка, что число неотрицательное
            int sign = POZ_Z_D(a);
            if (sign == -1) {
                printf("ОШИБКА: ошибка при проверке знака\n");
                freeNUMBZ(a);
                exit(1);
            }
            if (sign == 1) {
                printf("ОШИБКА: число отрицательное, преобразование в натуральное невозможно\n");
                freeNUMBZ(a);
                exit(1);
            }
            
            NUMBN* res = TRANS_Z_N(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось преобразовать в натуральное\n");
                freeNUMBZ(a);
                exit(1);
            }
            
            printf("Результат: ");
            printN(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBN(res);
            break;
        }
        
        case '6': {
            NUMBZ* a = inputZ("Введите первое число");
            NUMBZ* b = inputZ("Введите второе число");
            
            NUMBZ* res = ADD_ZZ_Z(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить сложение\n");
                freeNUMBZ(a);
                freeNUMBZ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printZ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBZ(b);
            freeNUMBZ(res);
            break;
        }
        
        case '7': {
            NUMBZ* a = inputZ("Введите уменьшаемое");
            NUMBZ* b = inputZ("Введите вычитаемое");
            
            NUMBZ* res = SUB_ZZ_Z(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить вычитание\n");
                freeNUMBZ(a);
                freeNUMBZ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printZ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBZ(b);
            freeNUMBZ(res);
            break;
        }
        
        case '8': {
            NUMBZ* a = inputZ("Введите первый множитель");
            NUMBZ* b = inputZ("Введите второй множитель");
            
            NUMBZ* res = MUL_ZZ_Z(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить умножение\n");
                freeNUMBZ(a);
                freeNUMBZ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printZ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBZ(b);
            freeNUMBZ(res);
            break;
        }
        
        case '9': {
            NUMBZ* a = inputZ("Введите делимое");
            NUMBZ* b = inputZ("Введите делитель");
            
            // Проверка делителя на ноль
            if (isZeroBZ(b)) {
                printf("ОШИБКА: деление на ноль\n");
                freeNUMBZ(a);
                freeNUMBZ(b);
                exit(1);
            }
            
            NUMBZ* res = DIV_ZZ_Z(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить деление\n");
                freeNUMBZ(a);
                freeNUMBZ(b);
                exit(1);
            }
            
            printf("Частное: ");
            printZ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBZ(b);
            freeNUMBZ(res);
            break;
        }
        
        case '10': {
            NUMBZ* a = inputZ("Введите делимое");
            NUMBZ* b = inputZ("Введите делитель");
            
            // Проверка делителя на ноль
            if (isZeroBZ(b)) {
                printf("ОШИБКА: деление на ноль\n");
                freeNUMBZ(a);
                freeNUMBZ(b);
                exit(1);
            }
            
            NUMBZ* res = MOD_ZZ_Z(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить остаток\n");
                freeNUMBZ(a);
                freeNUMBZ(b);
                exit(1);
            }
            
            printf("Остаток: ");
            printZ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBZ(b);
            freeNUMBZ(res);
            break;
        }
        
        case '0':
            return;
        
        default:
            printf("ОШИБКА: неверный выбор операции\n");
            exit(1);
    }
}

// ========== Меню для рациональных чисел ==========
/*
============================================================================
                    МЕНЮ ДЛЯ РАЦИОНАЛЬНЫХ ЧИСЕЛ (Q)
============================================================================
*/

void menuQ(void) {
    printf("\n========== РАЦИОНАЛЬНЫЕ ЧИСЛА ==========\n");
    printf(" 1 - RED_Q_Q   (Сокращение дроби)\n");
    printf(" 2 - INT_Q_B   (Проверка на целое)\n");
    printf(" 3 - TRANS_Z_Q (Преобразование целого в дробное)\n");
    printf(" 4 - TRANS_Q_Z (Преобразование дроби в целое)\n");
    printf(" 5 - ADD_QQ_Q  (Сложение дробей)\n");
    printf(" 6 - SUB_QQ_Q  (Вычитание дробей)\n");
    printf(" 7 - MUL_QQ_Q  (Умножение дробей)\n");
    printf(" 8 - DIV_QQ_Q  (Деление дробей)\n");
    printf(" 0 - Назад\n");
    printf("> ");
    
    char op;
    scanf(" %c", &op);
    
    switch(op) {
        case '1': {
            NUMBQ* a = inputQ("Введите дробь (в формате a/b или целое)");
            
            NUMBQ* res = RED_Q_Q(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось сократить дробь\n");
                freeNUMBQ(a);
                exit(1);
            }
            
            printf("Сокращённая дробь: ");
            printQ(res);
            printf("\n");
            
            freeNUMBQ(a);
            freeNUMBQ(res);
            break;
        }
        
        case '2': {
            NUMBQ* a = inputQ("Введите дробь (в формате a/b или целое)");
            
            int is_integer = INT_Q_B(a);
            // INT_Q_B возвращает 1 (да) или 0 (нет), ошибок не возвращает
            printf("Результат: %s\n", is_integer ? "дробь является целым числом" : "дробь не является целым числом");
            
            freeNUMBQ(a);
            break;
        }
        
        case '3': {
            NUMBZ* a = inputZ("Введите целое число");
            
            NUMBQ* res = TRANS_Z_Q(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось преобразовать целое в дробь\n");
                freeNUMBZ(a);
                exit(1);
            }
            
            printf("Результат: ");
            printQ(res);
            printf("\n");
            
            freeNUMBZ(a);
            freeNUMBQ(res);
            break;
        }
        
        case '4': {
            NUMBQ* a = inputQ("Введите дробь (в формате a/b или целое)");
            
            // Проверка, является ли дробь целым числом (знаменатель = 1 после сокращения)
            // Сначала сокращаем
            NUMBQ* reduced = RED_Q_Q(a);
            if (reduced == NULL) {
                printf("ОШИБКА: не удалось сократить дробь\n");
                freeNUMBQ(a);
                exit(1);
            }
            
            // Проверяем, равен ли знаменатель 1
            int is_one = (reduced->b.n == 1 && reduced->b.A[0] == 1);
            
            if (!is_one) {
                printf("ОШИБКА: дробь не является целым числом (знаменатель не равен 1)\n");
                freeNUMBQ(a);
                freeNUMBQ(reduced);
                exit(1);
            }
            
            NUMBZ* res = TRANS_Q_Z(reduced);
            freeNUMBQ(reduced);
            
            if (res == NULL) {
                printf("ОШИБКА: не удалось преобразовать дробь в целое\n");
                freeNUMBQ(a);
                exit(1);
            }
            
            printf("Результат: ");
            printZ(res);
            printf("\n");
            
            freeNUMBQ(a);
            freeNUMBZ(res);
            break;
        }
        
        case '5': {
            NUMBQ* a = inputQ("Введите первую дробь");
            NUMBQ* b = inputQ("Введите вторую дробь");
            
            // Проверка знаменателей на ноль (хотя inputQ уже не допускает)
            if (isZeroN(&a->b) || isZeroN(&b->b)) {
                printf("ОШИБКА: знаменатель не может быть нулём\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            NUMBQ* res = ADD_QQ_Q(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить сложение дробей\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printQ(res);
            printf("\n");
            
            freeNUMBQ(a);
            freeNUMBQ(b);
            freeNUMBQ(res);
            break;
        }
        
        case '6': {
            NUMBQ* a = inputQ("Введите первую дробь (уменьшаемое)");
            NUMBQ* b = inputQ("Введите вторую дробь (вычитаемое)");
            
            if (isZeroN(&a->b) || isZeroN(&b->b)) {
                printf("ОШИБКА: знаменатель не может быть нулём\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            NUMBQ* res = SUB_QQ_Q(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить вычитание дробей\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printQ(res);
            printf("\n");
            
            freeNUMBQ(a);
            freeNUMBQ(b);
            freeNUMBQ(res);
            break;
        }
        
        case '7': {
            NUMBQ* a = inputQ("Введите первую дробь");
            NUMBQ* b = inputQ("Введите вторую дробь");
            
            if (isZeroN(&a->b) || isZeroN(&b->b)) {
                printf("ОШИБКА: знаменатель не может быть нулём\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            NUMBQ* res = MUL_QQ_Q(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить умножение дробей\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printQ(res);
            printf("\n");
            
            freeNUMBQ(a);
            freeNUMBQ(b);
            freeNUMBQ(res);
            break;
        }
        
        case '8': {
            NUMBQ* a = inputQ("Введите делимое");
            NUMBQ* b = inputQ("Введите делитель");
            
            if (isZeroN(&a->b) || isZeroN(&b->b)) {
                printf("ОШИБКА: знаменатель не может быть нулём\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            // Проверка, что делитель не равен нулю
            int is_divisor_zero = (isZeroBZ(&b->a));
            if (is_divisor_zero) {
                printf("ОШИБКА: деление на ноль (числитель делителя равен нулю)\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            NUMBQ* res = DIV_QQ_Q(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить деление дробей\n");
                freeNUMBQ(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printQ(res);
            printf("\n");
            
            freeNUMBQ(a);
            freeNUMBQ(b);
            freeNUMBQ(res);
            break;
        }
        
        case '0':
            return;
        
        default:
            printf("ОШИБКА: неверный выбор операции\n");
            exit(1);
    }
}

// ========== Меню для многочленов ==========
/*
============================================================================
                    МЕНЮ ДЛЯ МНОГОЧЛЕНОВ (P)
============================================================================
*/

void menuP(void) {
    printf("\n========== МНОГОЧЛЕНЫ ==========\n");
    printf(" 1 - ADD_PP_P   (Сложение многочленов)\n");
    printf(" 2 - SUB_PP_P   (Вычитание многочленов)\n");
    printf(" 3 - MUL_PQ_P   (Умножение многочлена на рациональное число)\n");
    printf(" 4 - MUL_Pxk_P  (Умножение многочлена на x^k)\n");
    printf(" 5 - LED_P_Q    (Старший коэффициент)\n");
    printf(" 6 - DEG_P_N    (Степень многочлена)\n");
    printf(" 7 - FAC_P_Q    (Вынесение НОК знаменателей и НОД числителей)\n");
    printf(" 8 - MUL_PP_P   (Умножение многочленов)\n");
    printf(" 9 - DIV_PP_P   (Частное от деления многочленов)\n");
    printf("10 - MOD_PP_P   (Остаток от деления многочленов)\n");
    printf("11 - GCF_PP_P   (НОД многочленов)\n");
    printf("12 - DER_P_P    (Производная многочлена)\n");
    printf("13 - NMR_P_P    (Преобразование кратных корней в простые)\n");
    printf(" 0 - Назад\n");
    printf("> ");
    
    char op;
    scanf(" %c", &op);
    
    switch(op) {
        case '1': {
            NUMBP* a = inputP("Введите первый многочлен");
            NUMBP* b = inputP("Введите второй многочлен");
            
            NUMBP* res = ADD_PP_P(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить сложение многочленов\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            printf("Результат: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(b);
            freeNUMBP(res);
            break;
        }
        
        case '2': {
            NUMBP* a = inputP("Введите первый многочлен (уменьшаемое)");
            NUMBP* b = inputP("Введите второй многочлен (вычитаемое)");
            
            NUMBP* res = SUB_PP_P(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить вычитание многочленов\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            printf("Результат: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(b);
            freeNUMBP(res);
            break;
        }
        
        case '3': {
            NUMBP* a = inputP("Введите многочлен");
            NUMBQ* b = inputQ("Введите рациональное число");
            
            NUMBP* res = MUL_PQ_P(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось умножить многочлен на число\n");
                freeNUMBP(a);
                freeNUMBQ(b);
                exit(1);
            }
            
            printf("Результат: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBQ(b);
            freeNUMBP(res);
            break;
        }
        
        case '4': {
            NUMBP* a = inputP("Введите многочлен");
            
            int k;
            printf("Введите k (натуральное число, степень x^k): ");
            if (scanf("%d", &k) != 1) {
                printf("ОШИБКА: k должно быть целым неотрицательным числом\n");
                freeNUMBP(a);
                exit(1);
            }
            while (getchar() != '\n');
            
            if (k < 0) {
                printf("ОШИБКА: k не может быть отрицательным\n");
                freeNUMBP(a);
                exit(1);
            }
            
            NUMBP* res = MUL_Pxk_P(a, k);
            if (res == NULL) {
                printf("ОШИБКА: не удалось умножить многочлен на x^k\n");
                freeNUMBP(a);
                exit(1);
            }
            
            printf("Результат: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(res);
            break;
        }
        
        case '5': {
            NUMBP* a = inputP("Введите многочлен");
            
            // Проверка, что многочлен не нулевой
            if (a->m < 0 || a->C == NULL) {
                printf("ОШИБКА: нулевой многочлен не имеет старшего коэффициента\n");
                freeNUMBP(a);
                exit(1);
            }
            
            NUMBQ* res = LED_P_Q(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось получить старший коэффициент\n");
                freeNUMBP(a);
                exit(1);
            }
            
            printf("Старший коэффициент: ");
            printQ(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBQ(res);
            break;
        }
        
        case '6': {
            NUMBP* a = inputP("Введите многочлен");
            
            NUMBN* res = DEG_P_N(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось определить степень многочлена\n");
                freeNUMBP(a);
                exit(1);
            }
            
            printf("Степень многочлена: ");
            printN(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBN(res);
            break;
        }
        
        case '7': {
            NUMBP* a = inputP("Введите многочлен");
            
            NUMBQ* res = FAC_P_Q(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вынести НОК и НОД\n");
                freeNUMBP(a);
                exit(1);
            }
            
            printf("Вынесенный множитель: ");
            printQ(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBQ(res);
            break;
        }
        
        case '8': {
            NUMBP* a = inputP("Введите первый многочлен");
            NUMBP* b = inputP("Введите второй многочлен");
            
            NUMBP* res = MUL_PP_P(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить умножение многочленов\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            printf("Результат: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(b);
            freeNUMBP(res);
            break;
        }
        
        case '9': {
            NUMBP* a = inputP("Введите делимое (многочлен)");
            NUMBP* b = inputP("Введите делитель (многочлен)");
            
            // Проверка, что делитель не нулевой
            if (b->m < 0 || b->C == NULL) {
                printf("ОШИБКА: деление на нулевой многочлен\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            NUMBP* res = DIV_PP_P(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось выполнить деление многочленов\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            printf("Частное: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(b);
            freeNUMBP(res);
            break;
        }
        
        case '10': {
            NUMBP* a = inputP("Введите делимое (многочлен)");
            NUMBP* b = inputP("Введите делитель (многочлен)");
            
            if (b->m < 0 || b->C == NULL) {
                printf("ОШИБКА: деление на нулевой многочлен\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            NUMBP* res = MOD_PP_P(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить остаток от деления многочленов\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            printf("Остаток: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(b);
            freeNUMBP(res);
            break;
        }
        
        case '11': {
            NUMBP* a = inputP("Введите первый многочлен");
            NUMBP* b = inputP("Введите второй многочлен");
            
            // Проверка, что оба многочлена не нулевые
            if ((a->m < 0 || a->C == NULL) && (b->m < 0 || b->C == NULL)) {
                printf("ОШИБКА: НОД(0,0) не определён\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            NUMBP* res = GCF_PP_P(a, b);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить НОД многочленов\n");
                freeNUMBP(a);
                freeNUMBP(b);
                exit(1);
            }
            
            printf("НОД: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(b);
            freeNUMBP(res);
            break;
        }
        
        case '12': {
            NUMBP* a = inputP("Введите многочлен");
            
            NUMBP* res = DER_P_P(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось вычислить производную\n");
                freeNUMBP(a);
                exit(1);
            }
            
            printf("Производная: ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(res);
            break;
        }
        
        case '13': {
            NUMBP* a = inputP("Введите многочлен");
            
            NUMBP* res = NMR_P_P(a);
            if (res == NULL) {
                printf("ОШИБКА: не удалось преобразовать многочлен\n");
                freeNUMBP(a);
                exit(1);
            }
            
            printf("Преобразованный многочлен (кратные корни в простые): ");
            printP(res);
            printf("\n");
            
            freeNUMBP(a);
            freeNUMBP(res);
            break;
        }
        
        case '0':
            return;
        
        default:
            printf("ОШИБКА: неверный выбор операции\n");
            exit(1);
    }
}
