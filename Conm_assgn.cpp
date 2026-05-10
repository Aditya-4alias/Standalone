#include <stdio.h>
#include <stdlib.h> //for exit & modf
#include <conio.h>
#include <math.h>
int itt1, itt2, itt3;
double err = 0.0000001;
double f1(double x)
{
    return (pow(x, 4) - 2 * x - 6);
}
double f2(double x)
{
    return (pow(x, 3) - 4 * x - 5);
}
double f3(double x)
{
    return tan(x);
}
// Now derivatives of problems
double df1(double x)
{
    return (4 * pow(x, 3) - 2);
}
double df2(double x)
{
    return (3 * x * x - 4);
}
double df3(double x)
{
    return (1 / (cos(x) * cos(x)));
}

double bisection(double (*f)(double), double, double);

double RegularFalsi(double (*f)(double), double, double);

double NewtonRaphson(double (*f)(double), double (*df)(double), double);

void result(int, int, int);

void operation(double (*f)(double), double (*df)(double))
{
    double a, b, x0, root;
    itt1 = itt2 = itt3 = 0;
    printf("Enter the value of a and b for Bisection & Regular-falsi : ");
    scanf("%lf %lf", &a, &b);
    printf("Enter initial guess for Newton Raphson : ");
    scanf("%lf", &x0);
    root = bisection(f, a, b);
    if (root != -999)
    {
        printf("Root from Bisection method\t  : %.8lf, Iterations = %d\n", root, itt1);
        root = RegularFalsi(f, a, b);
        printf("Root from Regular-falsi method\t  : %.8lf, Iterations = %d\n", root, itt2);
        root = NewtonRaphson(f, df, x0);
        printf("Root from Newton's Raphson method : %.8lf, Iterations = %d\n\n", root, itt3);
        result(itt1, itt2, itt3);
    }
}
int main()
{
    system("cls");
    int ch;
    while (1)
    {
        system("cls");
        printf("select the question/options\n1) x^4 -2x -6\n2) x^3 -4x -5\n3) tan(x)\n4) Exit\n\nYour choice: ");
        scanf("%d", &ch);
        printf("\n");
        if (ch == 1)
            operation(f1, df1);
        else if (ch == 2)
            operation(f2, df2);
        else if (ch == 3)
            operation(f3, df3);
        else if (ch == 4)
        {
            printf("Program terminated");
            exit(1);
        }
        else
        {
            printf("Invalid choice, press any key to continue…\n");
            getch(); //to hold else completion.
        }
        getch(); //to hold clearscreen.
    }
    return 0;
}
double bisection(double (*f)(double), double a, double b)
{
    double m;
    if ((f(a) * f(b)) > 0)
    {
        printf("Invalid interval,root doesn't exist in it\n");
        return -999;
    }
    else if (f(a) == 0 || f(b) == 0)
    {
        printf("\nRoot is one of the interval bounds\n");
        return (f(a) == 0 ? a : b);
    }
    else
    {
        do
        {
            m = (a + b) / 2;
            if (f(m) == 0)
            {
                return m;
            }
            else if (f(a) * f(m) < 0)
            {
                b = m;
                itt1++;
            }
            else
            {
                a = m;
                itt1++;
            }
        } while (fabs(b - a) > err);
    }
    return m;
}
double RegularFalsi(double (*f)(double), double a, double b)
{
    double root1,root2;
    if ((f(a) * f(b)) > 0)
    {
        printf("Invalid interval,root doesn't exist in it\n");
        return -999;
    }
    else if (f(a) == 0 || f(b) == 0)
    {
        printf("Root is one of t interval bounds\n");
        return f(a) == 0 ? a : b;
    }
    else
    {
        root2 = (a * f(b) - b * f(a)) / (f(b) - f(a));
        do
        {
            root1 = root2;
            if (f(root2) == 0)
                break;
            else if (f(root2) * f(a) < 0)
            {
                b = root2;
                itt2++;
            }
            else
            {
                a = root2;
                itt2++;
            }
            root2 = (a * f(b) - b * f(a)) / (f(b) - f(a));
        } while (fabs((root1 - root2)) > err);
    }
    return root2;
}
double NewtonRaphson(double (*f)(double), double (*df)(double), double x)
{
    double h = f(x) / df(x);
    while (fabs(h) >= err)
    {
        h = f(x) / df(x);
        x = x - h;
        itt3++;
    }
    return x;
}
void result(int n1, int n2, int n3)
{
    if (n1 >= n2 && n1 >= n3)
    {
        if (n2 >= n3)
            printf("Convergence rate :\nNewton's Raphson's > Regular-falsi > Bisection");
        else
            printf("Convergence rate :\nRegular-falsi > Newton's Raphson > Bisection");
    }
    else if (n2 >= n1 && n2 >= n3)
    {
        if (n1 >= n3)
            printf("Convergence rate :\nNewton's Raphson > Bisection > Regular-falsi");
        else
            printf("Convergence rate :\nBisection > Newton's Raphson > Regular-falsi");
    }
    else if (n3 >= n1 && n3 >= n2)
    {
        if (n1 >= n2)
            printf("Convergence rate :\nRegular-falsi > Bisection > Newton's Raphson");
        else
            printf("Convergence rate :\nBisection > Regular-falsi > Newton's Raphson");
    }
    printf("\n\nPress any key to continue.....\n");
}
