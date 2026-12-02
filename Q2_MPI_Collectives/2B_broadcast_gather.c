
#include <stdio.h>
#include <mpi.h>

void check(int error, int rank)
{
    if (error != MPI_SUCCESS)
    {
        char error_msg[MPI_MAX_ERROR_STRING];
        int length;

        MPI_Error_string(error, error_msg, &length);
        printf("Process %d: %s\n", rank, error_msg);
        MPI_Abort(MPI_COMM_WORLD, error);
    }
}

int is_prime(int n)
{
    if (n < 2)
        return 0;

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    int rank, size;
    int range[2];
    int start, end;
    int local_count = 0;
    int total_count = 0;
    int *counts = NULL;

    // Start MPI
    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    // Get process information
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank), rank);
    check(MPI_Comm_size(MPI_COMM_WORLD, &size), rank);

    // Root process reads the range
    if (rank == 0)
    {
        range[0] = 2;
        range[1] = 100000;
    }

    // Broadcast the range to all processes
    check(MPI_Bcast(range, 2, MPI_INT, 0, MPI_COMM_WORLD), rank);

    start = range[0];
    end = range[1];

    // Divide the range among processes
    int total_numbers = end - start + 1;
    int chunk = total_numbers / size;
    int remainder = total_numbers % size;

    int local_start = start + rank * chunk;
    int local_end = local_start + chunk - 1;

    if (rank == size - 1)
        local_end += remainder;

    // Count prime numbers in the assigned range
    for (int i = local_start; i <= local_end; i++)
    {
        if (is_prime(i))
            local_count++;
    }

    // Root allocates space for all process counts
    if (rank == 0)
    {
        counts = (int *)malloc(size * sizeof(int));

        if (counts == NULL)
        {
            printf("Memory allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    // Gather local counts at the root process
    check(MPI_Gather(&local_count, 1, MPI_INT,
                     counts, 1, MPI_INT,
                     0, MPI_COMM_WORLD), rank);

    // Root calculates the final count
    if (rank == 0)
    {
        for (int i = 0; i < size; i++)
            total_count += counts[i];

        printf("\nRange: %d to %d\n", start, end);
        printf("Number of processes: %d\n", size);
        printf("Total prime numbers: %d\n", total_count);

        free(counts);
    }

    // Finish MPI
    MPI_Finalize();

    return 0;
}
