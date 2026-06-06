

#include <omp.h>
#include <stdio.h>

int main()
{
    /* Create a parallel region — all threads execute this block */
    #pragma omp parallel
    {
        /* Each thread gets its own local copy of ID */
        int ID = omp_get_thread_num();

        /* Print the greeting with thread ID */
        printf(" hello(%d) ", ID);
        printf(" world(%d) \n", ID);
    }

    return 0;
}
