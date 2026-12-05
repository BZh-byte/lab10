#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#endif
#define PI 3.141592653589793

double area_triangle(double s, double a)
{
    return s*s*tan(a*PI/180)/4;
}
void definition(void)
{
    printf("Остроугольный треугольник - треугольник, все углы которого меньше 90 градусов.\n");
}
void draw_triangle(int s, double a, char znak)
{
    int h, i, j, l, p;
    h = (int)((s-1)*tan(a*PI/180)/4 + 0.5);
    if (h < 2) h = 2;
    if (h > 35) h = 35;
    for (i = 0; i < h; i++) {
        l = (s-1)/2 - i*((s-1)/2)/(h-1);
        p = s-1-l;
        for (j = 0; j < s; j++) {
            if (i == h-1 || j == l || j == p) putchar(znak);
            else putchar(' ');
        }
        putchar('\n');
    }
}
double get_angle(void)
{
    double a;
    printf("Введите угол при основании (градусы): ");
    if (scanf("%lf", &a) != 1) return 0;
    return a;
}
double compare_triangle(double s1, double a1, double s2, double a2)
{
    return area_triangle(s1,a1)-area_triangle(s2,a2);
}
int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    int n, s, s2;
    double a, a2;
    char znak;
    printf("1 - Площадь\n2 - Определение\n3 - Рисунок\n4 - Сравнение площадей\n");
    if (scanf("%d", &n) != 1) return 1;
    if (n == 2) { definition(); return 0; }
    if (n < 1 || n > 4) { printf("Ошибка выбора\n"); return 1; }
    printf("Введите основание (нечетное число от 5 до 79): ");
    if (scanf("%d", &s) != 1) return 1;
    a = get_angle();
    if (s < 5 || s > 79 || s%2 == 0 || !(a > 45 && a < 90)) { printf("Ошибка размеров\n"); return 1; }
    switch (n) {
    case 1: printf("Площадь = %.6f\n", area_triangle(s,a)); break;
    case 3:
        printf("Введите символ: ");
        if (scanf(" %c", &znak) != 1) return 1;
        draw_triangle(s,a,znak); break;
    case 4:
        printf("Введите основание второго треугольника: ");
        if (scanf("%d", &s2) != 1) return 1;
        a2 = get_angle();
        if (s2 < 5 || s2 > 79 || s2%2 == 0 || !(a2 > 45 && a2 < 90)) { printf("Ошибка размеров\n"); return 1; }
        printf("Разность площадей = %.6f\n", compare_triangle(s,a,s2,a2)); break;
    }
    return 0;
}
