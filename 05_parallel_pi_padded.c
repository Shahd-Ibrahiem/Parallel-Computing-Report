#include <omp.h>
#include <stdio.h>

static long num_steps = 100000;
double step;

/* 64-byte cache line / 8 bytes per double = 8 doubles per cache line */
#define PAD         8
#define NUM_THREADS 4

void main()
{
    int i, nthreads;
    double pi;

    /*
     * 2D padded array: each row (sum[i]) is PAD doubles wide = 64 bytes = 1 cache line.
     * Thread i only writes to sum[i][0], so no two threads share a cache line.
     */
    double sum[NUM_THREADS][PAD];

    step = 1.0 / (double) num_steps;
    omp_set_num_threads(NUM_THREADS);

    #pragma omp parallel
    {
        int i, id, nthrds;
        double x;

        id     = omp_get_thread_num();
        nthrds = omp_get_num_threads();

        /* Only thread 0 saves the thread count — avoids write conflict */
        if (id == 0) nthreads = nthrds;

        /* Cyclic distribution — identical to Problem 4 */
        for (i = id, sum[id][0] = 0.0; i < num_steps; i = i + nthrds) {
            x = (i + 0.5) * step;

            /*
             * Access sum[id][0] only — each thread's value is on its own
             * cache line, so there is NO false sharing between threads.
             */
            sum[id][0] += 4.0 / (1.0 + x * x);
        }
    }
    /* Implicit barrier — all partial sums are ready */

    /* Serial reduction */
    for (i = 0, pi = 0.0; i < nthreads; i++)
        pi += sum[i][0] * step;

    printf("pi = %.10f\n", pi);
}
