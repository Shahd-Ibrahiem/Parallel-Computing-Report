#include <omp.h>
#include <stdio.h>
static long num_steps = 100000;
double step;

#define NUM_THREADS 4

void main()
{
    int i, nthreads;
    double pi;

    /*
     * Promote the scalar accumulator to an array dimensioned by thread count.
     * This avoids race conditions: each thread writes only to sum[its_id].
     */
    double sum[NUM_THREADS];

    step = 1.0 / (double) num_steps;
    omp_set_num_threads(NUM_THREADS);

    #pragma omp parallel
    {
        int i, id, nthrds;
        double x;

        id     = omp_get_thread_num();
        nthrds = omp_get_num_threads();

        /*
         * Only thread 0 saves the actual thread count to the global variable.
         * If all threads wrote to nthreads simultaneously it would be a race condition.
         */
        if (id == 0) nthreads = nthrds;

        
        for (i = id, sum[id] = 0.0; i < num_steps; i = i + nthrds) {
            x = (i + 0.5) * step;
            sum[id] += 4.0 / (1.0 + x * x);
        }
    }
    /* Implicit barrier — all threads have finished their partial sums */

    /* Serial reduction: master thread combines all partial sums */
    for (i = 0, pi = 0.0; i < nthreads; i++)
        pi += sum[i] * step;

    printf("pi = %.10f\n", pi);
}
