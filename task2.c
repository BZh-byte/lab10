#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#endif
double sin_n(double x, int N)
{
    double s = 0, t = x;
    int k;
    for (k = 1; k <= N; k++) {
        s += t;
        t *= -x*x / ((2.0*k)*(2.0*k+1));
    }
    return s;
}
double sin_eps(double x, double eps)
{
    double s = 0, t = x;
    int k = 1;
    while (fabs(t) >= eps) {
        s += t;
        t *= -x*x / ((2.0*k)*(2.0*k+1));
        k++;
    }
    return s;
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
    if (scanf("%lf%d%lf", &x,&N,&eps) != 3 || !isfinite(x) || N < 1 || N > 1000 || eps <= 0 || !isfinite(eps)) return 1;
    x = remainder(x, 6.283185307179586);
    a = sin(x); b = sin_n(x,N); c = sin_eps(x,eps);
    printf("Стандартная функция: %.10f\nРяд из N членов: %.10f\nРяд с точностью: %.10f\nОтклонения: %.3e %.3e\n",a,b,c,fabs(a-b),fabs(a-c));
    return 0;
}
