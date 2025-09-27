#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Functions for reserching
double f1 (double x);
double f2 (double x);
double f3 (double x);
// Derivatives of functions
double f1p (double x);
double f2p (double x);
double f3p (double x);
// Functions for testing
double test1 (double x);
double test2 (double x);
double test3 (double x);
// Derivatives of functions for testing
double test1p (double x);
double test2p (double x);
double test3p (double x);

// Number of iterations in integral computation
static long long unsigned iterations = 0;

// Finding roots in a combined method
static double root(double (*f)(double), double (*g)(double), double (*fp)(double), double (*gp)(double), double a, double b, double e1) {
    iterations = 0;
    double xa = a;
    double xb = b;
    double F1 = f((a + b) / 2) - g((a + b) / 2);
    double Fa = f(a) - g(a);
    double Fb = f(b) - g(b);
    
    // In case of different directions of functions graphs
    if ((Fa * (F1 - (Fa + Fb)/2)) < 0) {
        xa = b;
        xb = a;
        e1 *= -1;
    }

    while ((((f(xa) - g(xa)) * (f(xa + e1) - g(xa + e1))) > 0) || (((f(xb) - g(xb)) * (f(xb - e1) - g(xb - e1))) > 0)) {
        iterations++;
        xa = (xa*(f(xb) - g(xb)) - xb*(f(xa) - g(xa))) / ((f(xb) - g(xb)) - (f(xa) - g(xa)));
        xb = xb - ((f(xb) - g(xb)) / (fp(xb) - gp(xb)));
    }
    double x = (xa + xb) / 2;

    return x;
}

// Trapezoid formula
static double integralhelp(double (*f)(double), double a, double b, int n) { 
    double x = 0;
    double h = (b - a) / n;
    
    for (int i = 0; i < n; i++) {
        if ((i == 0) || (i == n)) {
            x += f(a + i*h) * 0.5;
        } else {
            x += f(a + i*h);
        }
    }
   
    return h * x;
}

// Integral computation
static double integral(double (*f)(double), double a, double b, double e2) {
    int n = 10;
    double I = integralhelp(f, a, b, n);
    double In = 0;
    double toch = 10;
    
    while (toch > e2) {
        n *= 2;
        In = integralhelp(f, a, b, n);
        toch = (I - In) / 3;
    }
    
    return In;
}

int main(int argc, char* argv[]) {
    double (*f[6]) (double) = {f1, f2, f3, test1, test2, test3};
    double (*fp[6]) (double) = {f1p, f2p, f3p, test1p, test2p, test3p};
    if (argc > 3) {
        printf("This program doesn't support more than one argument at once\n");
    } else if (argc > 1) {
        if ((strcmp(argv[1], "-h") == 0) || (strcmp(argv[1], "--help") == 0)) {
            if (argc == 3) {
                printf("Incorrect input");
                return 1;
            }
            // Printing all possible options
            printf("--help\n");
            printf("-h\n");
            printf("--root\n");
            printf("-r\n");
            printf("--iterations\n");
            printf("-i\n");
            printf("--test-root\n");
            printf("-R\n");
            printf("--test-integral\n");
            printf("-I\n");
        } else if ((strcmp(argv[1], "-r") == 0) || (strcmp(argv[1], "--root") == 0)) {
            if (argc == 3) {
                printf("Incorrect input");
                return 1;
            }
            // Printing all roots
            printf("%lf\n", root(f1, f2, f1p, f2p, 3.8, 4, 0.00001));
            printf("%lf\n", root(f1, f3, f1p, f3p, 0.8, 1, 0.00001));
            printf("%lf\n", root(f2, f3, f2p, f3p, 3, 3.4, 0.00001));
        } else if ((strcmp(argv[1], "-i") == 0) || (strcmp(argv[1], "--iterations") == 0)) {
            if (argc == 3) {
                printf("Incorrect input");
                return 1;
            }
            // Finding number of all iterations and printing it
            long long unsigned counter = 0;
            root(f1, f2, f1p, f2p, 3.8, 4, 0.00001);
            counter += iterations;
            root(f1, f3, f1p, f3p, 0.8, 1, 0.00001);
            counter += iterations;
            root(f2, f3, f2p, f3p, 3, 3.4, 0.00001);
            counter += iterations;
            printf("%llu\n", counter);
        } else if ((strcmp(argv[1], "-R") == 0) || (strcmp(argv[1], "--test-root") == 0)) {
            if (argc != 3) {
                printf("Incorrect input");
                return 1;
            }
            int t1, t2;
            double a, b, e, r;
            int testarg = sscanf(argv[2], "%d:%d:%lf:%lf:%lf:%lf", &t1, &t2, &a, &b, &e, &r);
            if ((testarg != 6) || (t1 < 4) || (t2 < 4) || (t1 > 6) || (t2 > 6)) {
                printf("Incorrect input");
                return 1;
            }
            t1--;
            t2--;
            double testroot = root(f[t1], f[t2], fp[t1], fp[t2], a, b, e);
            // Printing tested root and miscalculations
            printf("%lf %lf %lf\n", testroot, fabs(fabs(testroot) - fabs(r)), fabs(fabs(testroot) - fabs(r)) / fabs(r));
        } else if ((strcmp(argv[1], "-I") == 0) || (strcmp(argv[1], "--test-integral") == 0)) {
            if (argc != 3) {
                printf("Incorrect input");
                return 1;
            }
            int t1;
            double a, b, e, r;
            int testarg = sscanf(argv[2], "%d:%lf:%lf:%lf:%lf", &t1, &a, &b, &e, &r);
            if ((testarg != 5) || (t1 < 4) || (t1 > 6)) {
                printf("Incorrect input");
                return 1;
            }
            t1--;
            double testint = integral(f[t1], a, b, e);
            // Printing tested integral and miscalculations
            printf("%lf %lf %lf\n", testint, fabs(fabs(testint) - fabs(r)), fabs(fabs(testint) - fabs(r)) / fabs(r));
        } else {
            printf("Incorrect input");
            return 1;
        }
    } else {
        // Printing all roots and integrals
        double r1 = root(f1, f2, f1p, f2p, 3.8, 4, 0.00001);
        double r2 = root(f1, f3, f1p, f3p, 0.8, 1, 0.00001);
        double r3 = root(f2, f3, f2p, f3p, 3, 3.4, 0.00001);
        printf("%lf %lf %lf\n", r1, r2, r3);
        double i1 = integral(f1, r2, r1, 0.00001);
        double i2 = integral(f2, r3, r1, 0.00001);
        double i3 = integral(f3, r2, r3, 0.00001);
        printf("%lf\n", i1 - i2 - i3);
    }

    return 0;
}
