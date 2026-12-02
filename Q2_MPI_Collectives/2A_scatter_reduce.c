
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 1000000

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

int main(int argc, char *argv[])
{
    int rank, size;
    int local_n;
    long long *arr = NULL;
    long long *local_arr;
    long long local_sum = 0;
    long long total_sum = 0;
    long long expected_sum;
    double start_time, end_time;

    // Start MPI
    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    // Get process information
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank), rank);
    check(MPI_Comm_size(MPI_COMM_WORLD, &size), rank);

    if (N % size != 0)
    {
        if (rank == 0)
            printf("N must be divisible by the number of processes.\n");

        MPI_Finalize();
        return 0;
    }

    local_n = N / size;

    local_arr = (long long *)malloc(local_n * sizeof(long long));

    if (local_arr == NULL)
    {
        printf("Process %d: Memory allocation failed.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Root process creates the complete array
    if (rank == 0)
    {
        arr = (long long *)malloc(N * sizeof(long long));

        if (arr == NULL)
        {
            printf("Memory allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        for (int i = 0; i < N; i++)
            arr[i] = i + 1;
    }

    // Synchronize processes before starting the timer
    check(MPI_Barrier(MPI_COMM_WORLD), rank);
    start_time = MPI_Wtime();

    // Distribute equal parts of the array
    check(MPI_Scatter(arr, local_n, MPI_LONG_LONG_INT,
                      local_arr, local_n, MPI_LONG_LONG_INT,
                      0, MPI_COMM_WORLD), rank);

    // Calculate the local sum
    for (int i = 0; i < local_n; i++)
        local_sum += local_arr[i];

    // Combine all local sums at the root process
    check(MPI_Reduce(&local_sum, &total_sum, 1,
                     MPI_LONG_LONG_INT, MPI_SUM,
                     0, MPI_COMM_WORLD), rank);

    end_time = MPI_Wtime();

    // Verify the result at the root process
    if (rank == 0)
    {
        expected_sum = (long long)N * (N + 1) / 2;

        printf("\nNumber of processes: %d\n", size);
        printf("Total sum: %lld\n", total_sum);
        printf("Expected sum: %lld\n", expected_sum);
        printf("Execution time: %.6f seconds\n", end_time - start_time);

        if (total_sum == expected_sum)
            printf("Result verified successfully!\n");
        else
            printf("Result is incorrect!\n");

        free(arr);
    }

    free(local_arr);

    // Finish MPI
    MPI_Finalize();

    return 0;
}
