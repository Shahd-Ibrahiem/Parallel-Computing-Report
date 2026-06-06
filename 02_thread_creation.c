#include <omp.h>
#include <stdio.h>

/* Function called by each thread with its own ID and shared array */
void pooh(int ID, double *A)
{
    /* Thread-specific work on a distinct slot of the shared array */
    A[ID] = (double)ID * 2.0;
    printf("Thread %d processed A[%d] = %.1f\n", ID, ID, A[ID]);
}

int main()
{
    double A[1000];  /* Shared array — a single copy accessible by all threads */

    /* Create exactly 4 threads using the num_threads clause */
    #pragma omp parallel num_threads(4)
    {
        int ID = omp_get_thread_num();

        pooh(ID, A);   /* Each thread calls pooh() with its own thread ID */
    }
    /* Implicit barrier here — all threads must finish before continuing */

    printf("all done\n");
    return 0;
}
