#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#endif
double fa(double x)
{
    if (x <= 3) return x*x - 3*x + 9;
    return 1.0 / (x*x*x + 3);
}
double fb(double x)
{
    return x * exp(sin(x*x));
}
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    double x, a, b;
    int n;
    printf("Введите x: ");
    if (scanf("%lf", &x) != 1) return 1;
    a = fa(x); b = fb(x);
    printf("1 - Первая функция\n2 - Вторая функция\n3 - Произведение\n4 - Разность квадратов\n5 - Удвоенная сумма\n6 - Все результаты\n");
    if (scanf("%d", &n) != 1) return 1;
    switch (n) {
    case 1: printf("F1 = %.6f\n", a); break;
    case 2: printf("F2 = %.6f\n", b); break;
    case 3: printf("Произведение = %.6f\n", a*b); break;
    case 4: printf("Разность квадратов = %.6f\n", a*a-b*b); break;
    case 5: printf("Удвоенная сумма = %.6f\n", 2*(a+b)); break;
    case 6: printf("F1 = %.6f\nF2 = %.6f\nПроизведение = %.6f\nРазность квадратов = %.6f\nУдвоенная сумма = %.6f\n", a,b,a*b,a*a-b*b,2*(a+b)); break;
    default: printf("Ошибка выбора\n");
    }
    return 0;
}
