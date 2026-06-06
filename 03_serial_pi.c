
#include <stdio.h>

static long num_steps = 100000;  /* Number of integration intervals */
double step;

int main()
{
    int i;
    double x, pi, sum = 0.0;

    step = 1.0 / (double) num_steps;  /* Width of each rectangle */

    for (i = 0; i < num_steps; i++) {
        /* Midpoint of rectangle i */
        x = (i + 0.5) * step;

        /* Add the height of the rectangle (Riemann sum) */
        sum = sum + 4.0 / (1.0 + x * x);
    }

    pi = step * sum;   /* Multiply sum by step width to get area = Pi */
    printf("pi = %.10f\n", pi);
    return 0;
}
