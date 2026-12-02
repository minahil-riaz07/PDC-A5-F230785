
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

void check(int error, int rank)
{
    if (error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI error in process %d\n", rank);
        MPI_Abort(MPI_COMM_WORLD, error);
    }
}

void blocking_ring(int rank, int size)
{
    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    int sent = rank;
    int received;

    MPI_Status status;

    if (rank % 2 == 0)
    {
        // Even processes send first.
        check(MPI_Send(&sent, 1, MPI_INT, next, 10, MPI_COMM_WORLD), rank);

        // Then receive from the previous process.
        check(MPI_Recv(&received, 1, MPI_INT, prev, 10,
                       MPI_COMM_WORLD, &status), rank);
    }
    else
    {
        // Odd processes receive first.
        check(MPI_Recv(&received, 1, MPI_INT, prev, 10,
                       MPI_COMM_WORLD, &status), rank);

        // Then send their rank to the next process.
        check(MPI_Send(&sent, 1, MPI_INT, next, 10, MPI_COMM_WORLD), rank);
    }

    if (received != prev)
    {
        fprintf(stderr, "Wrong value received by process %d\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, received, prev);
    fflush(stdout);
}

void nonblocking_ring(int rank, int size)
{
    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    int sent = rank;
    int received;

    MPI_Request requests[2];

    // Post the receive operation.
    check(MPI_Irecv(&received, 1, MPI_INT, prev, 20,
                    MPI_COMM_WORLD, &requests[0]), rank);

    // Post the send operation.
    check(MPI_Isend(&sent, 1, MPI_INT, next, 20,
                    MPI_COMM_WORLD, &requests[1]), rank);

    // Wait for both operations to finish.
    check(MPI_Waitall(2, requests, MPI_STATUSES_IGNORE), rank);

    if (received != prev)
    {
        fprintf(stderr, "Wrong value received by process %d\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, received, prev);
    fflush(stdout);
}

int main(int argc, char *argv[])
{
    int rank, size;

    // Start MPI.
    int error = MPI_Init(&argc, &argv);

    if (error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI initialization failed\n");
        return EXIT_FAILURE;
    }

    // Enable error checking.
    check(MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN), 0);

    // Get process rank and total number of processes.
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank), 0);
    check(MPI_Comm_size(MPI_COMM_WORLD, &size), 0);

    if (size < 2)
    {
        if (rank == 0)
            printf("Run with at least 2 processes.\n");

        MPI_Finalize();
        return EXIT_FAILURE;
    }

    if (rank == 0)
        printf("\n=== Blocking Ring ===\n");

    // Synchronize before starting the blocking version.
    check(MPI_Barrier(MPI_COMM_WORLD), rank);

    blocking_ring(rank, size);

    // Wait until all blocking communication is complete.
    check(MPI_Barrier(MPI_COMM_WORLD), rank);

    if (rank == 0)
        printf("\n=== Non-Blocking Ring ===\n");

    // Synchronize before starting the non-blocking version.
    check(MPI_Barrier(MPI_COMM_WORLD), rank);

    nonblocking_ring(rank, size);

    // Wait for all processes to finish.
    check(MPI_Barrier(MPI_COMM_WORLD), rank);

    // Finish MPI.
    error = MPI_Finalize();

    if (error != MPI_SUCCESS)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
