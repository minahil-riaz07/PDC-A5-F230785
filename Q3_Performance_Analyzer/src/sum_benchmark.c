
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

int main(int argc, char *argv[])
{
    int rank, size;
    long long n;
    long long local_sum = 0;
    long long total_sum = 0;
    long long start, end;
    double start_time, end_time;

    // Start MPI
    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    // Get process information
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank), rank);
    check(MPI_Comm_size(MPI_COMM_WORLD, &size), rank);

    if (argc != 3)
    {
        if (rank == 0)
            printf("Usage: ./sum_benchmark serial|parallel N\n");

        MPI_Finalize();
        return 1;
    }

    n = atoll(argv[2]);

    if (n <= 0)
    {
        if (rank == 0)
            printf("N must be greater than zero.\n");

        MPI_Finalize();
        return 1;
    }

    // Start serial calculation
    if (strcmp(argv[1], "serial") == 0)
    {
        if (size != 1)
        {
            if (rank == 0)
                printf("Serial mode requires one process.\n");

            MPI_Finalize();
            return 1;
        }

        check(MPI_Barrier(MPI_COMM_WORLD), rank);
        start_time = MPI_Wtime();

        for (long long i = 1; i <= n; i++)
            local_sum += i;

        end_time = MPI_Wtime();

        total_sum = local_sum;
    }

    // Start parallel calculation
    else if (strcmp(argv[1], "parallel") == 0)
    {
        long long numbers_per_process = n / size;
        long long remainder = n % size;

        start = rank * numbers_per_process + 1;
        end = start + numbers_per_process - 1;

        if (rank == size - 1)
            end += remainder;

        check(MPI_Barrier(MPI_COMM_WORLD), rank);
        start_time = MPI_Wtime();

        for (long long i = start; i <= end; i++)
            local_sum += i;

        // Combine all partial sums
        check(MPI_Reduce(&local_sum, &total_sum, 1,
                         MPI_LONG_LONG_INT, MPI_SUM,
                         0, MPI_COMM_WORLD), rank);

        end_time = MPI_Wtime();
    }
    else
    {
        if (rank == 0)
            printf("Invalid mode. Use serial or parallel.\n");

        MPI_Finalize();
        return 1;
    }

    // Print results from the root process
    if (rank == 0)
    {
        printf("TIME,%.9f,%lld\n",
               end_time - start_time, total_sum);
    }

    // Finish MPI
    MPI_Finalize();

    return 0;
}
