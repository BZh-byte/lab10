# Задание 2. Индивидуальный вариант 8

## Условие задачи

Вычислить tan(x) стандартной функцией, суммой N членов ряда и рядом с заданной точностью. Область определения ряда: |x| < π/2.

$\tan x=x+\frac{x^3}{3}+\frac{2x^5}{15}+\frac{17x^7}{315}+\frac{62x^9}{2835}+\ldots$

## 1. Алгоритм и блок-схема

1. Ввести x, N и точность.
2. Проверить допустимость значений.
3. Вычислить тангенс тремя способами. Следующие члены ряда вычисляются через предыдущие из равенства производной тангенса 1 + tan²(x).
4. Вывести результаты и абсолютные отклонения. Для точности используется оценка остатка ряда; предел — 1000 членов.

### Блок-схема

![Блок-схема](images/block_scheme.png)

[Открыть блок-схему](images/block_scheme.png)

## 2. Реализация программы

```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#endif
#define PI 3.141592653589793
#define MAX 1000

/* Коэффициенты ряда для tan(x): t[0] = x.
   Из равенства (tan x)' = 1 + tan^2 x получаем следующие члены. */
double tan_n(double x, int N)
{
    double t[MAX], s = x;
    int k, j;
    t[0] = x;
    for (k = 1; k < N; k++) {
        t[k] = 0;
        for (j = 0; j < k; j++)
            t[k] += t[j] * t[k-1-j];
        t[k] *= x / (2*k+1);
        s += t[k];
    }
    return s;
}
double tan_eps(double x, double eps)
{
    double t[MAX], s = x, q = 4*x*x/(PI*PI);
    int k, j;
    t[0] = x;
    for (k = 1; k < MAX; k++) {
        t[k] = 0;
        for (j = 0; j < k; j++)
            t[k] += t[j] * t[k-1-j];
        t[k] *= x / (2*k+1);
        if (fabs(t[k])/(1-q) < eps) return s;
        s += t[k];
    }
    return NAN;
}
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    double x, eps, a, b, c;
    int N;
    printf("Введите x (радианы), N и точность: ");
    if (scanf("%lf%d%lf", &x,&N,&eps) != 3 || !isfinite(x) || fabs(x) >= PI/2 || N < 1 || N > MAX || eps <= 0 || !isfinite(eps)) {
        printf("Ошибка ввода\n"); return 1;
    }
    a = tan(x); b = tan_n(x,N); c = tan_eps(x,eps);
    printf("Стандартная функция: %.10f\nРяд из N членов: %.10f\nОтклонение: %.3e\n",a,b,fabs(a-b));
    if (isnan(c)) printf("Точность не достигнута за 1000 членов\n");
    else printf("Ряд с точностью: %.10f\nОтклонение: %.3e\n",c,fabs(a-c));
    return 0;
}
```

## 3. Результат работы программы

Ввод:
```text
0.5 5 0.000001
```

Вывод:
```text
Введите x (радианы), N и точность: Стандартная функция: 0.5463024898
Ряд из N членов: 0.5462976742
Отклонение: 4.816e-06
Ряд с точностью: 0.5463020019
Отклонение: 4.879e-07
```

## 4. Информация о разработчике

Жаворонков Богдан, бТИИ-262.
