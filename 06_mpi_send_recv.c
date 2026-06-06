#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 1000000

int main(int argc, char** argv) {
    int rank, size;
    long long local_sum = 0;
    long long global_sum = 0;

    /* 1. Initialize the MPI environment */
    MPI_Init(&argc, &argv);

    /* 2. Get total number of processes and the current process rank */
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    /* Split the work evenly among processes (SPMD Paradigm) */
    int chunk_size = ARRAY_SIZE / size;
    int start_idx = rank * chunk_size;
    int end_idx = (rank == size - 1) ? ARRAY_SIZE : start_idx + chunk_size;

    /* Every process computes its assigned local chunk in its private memory */
    for (int i = start_idx; i < end_idx; i++) {
        local_sum += i;
    }

    printf("Process %d calculated local partial sum: %lld\n", rank, local_sum);

    /* 3. Point-to-Point Communication using Explicit Send & Recv */
    if (rank != 0) {
        /* Worker Processes: Send local_sum to the Master Node (Rank 0) 
         Envelope: target destination = 0, message tag = 100 */
        MPI_Send(&local_sum, 1, MPI_LONGLONG, 0, 100, MPI_COMM_WORLD);
    } 
    else {
        /* Master Node (Rank 0): Start by adding its own local calculation */
        global_sum = local_sum;

        /* Loop through all other processes to receive their partial sums */
        for (int source_rank = 1; source_rank < size; source_rank++) {
            long long received_sum = 0;
            
            /* Envelope: source rank = source_rank, message tag = 100 */
            MPI_Recv(&received_sum, 1, MPI_LONGLONG, source_rank, 100, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            
            /* Accumulate the incoming data safely */
            global_sum += received_sum;
        }

        /* Output the final coordinated result */
        printf("\n============================================\n");
        printf("Master Node (Rank 0) Final Combined Result: %lld\n", global_sum);
        printf("============================================\n");
    }

    /* 4. Terminate the MPI environment */
    MPI_Finalize();
    return 0;
}