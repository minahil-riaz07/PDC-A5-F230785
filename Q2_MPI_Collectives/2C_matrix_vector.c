
#include <stdio.h>
#include <mpi.h>

#define N 8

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
    int rank = 0, size;
    int A[N * N];
    int x[N];
    int y[N];
    int local_A[N * N];
    int local_y[N];
    int rows_per_process;
    int correct = 1;

    // Start MPI
    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    // Get process information
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank), rank);
    check(MPI_Comm_size(MPI_COMM_WORLD, &size), rank);

    if (size != 2 && size != 4)
    {
        if (rank == 0)
            printf("Please run with 2 or 4 processes.\n");

        MPI_Finalize();
        return 0;
    }

    rows_per_process = N / size;

    // Root process initializes matrix and vector
    if (rank == 0)
    {
        for (int i = 0; i < N; i++)
        {
            x[i] = i + 1;

            for (int j = 0; j < N; j++)
                A[i * N + j] = i + j;
        }
    }

    // Broadcast vector to all processes
    check(MPI_Bcast(x, N, MPI_INT, 0, MPI_COMM_WORLD), rank);

    // Distribute matrix rows among processes
    check(MPI_Scatter(A, rows_per_process * N, MPI_INT,
                     local_A, rows_per_process * N, MPI_INT,
                     0, MPI_COMM_WORLD), rank);

    // Calculate local matrix-vector multiplication
    for (int i = 0; i < rows_per_process; i++)
    {
        local_y[i] = 0;

        for (int j = 0; j < N; j++)
            local_y[i] += local_A[i * N + j] * x[j];
    }

    // Collect final results at root process
    check(MPI_Gather(local_y, rows_per_process, MPI_INT,
                     y, rows_per_process, MPI_INT,
                     0, MPI_COMM_WORLD), rank);

    // Verify result using serial calculation
    if (rank == 0)
    {
        printf("\nMatrix-Vector Multiplication Result:\n");

        for (int i = 0; i < N; i++)
        {
            int expected = 0;

            for (int j = 0; j < N; j++)
                expected += (i + j) * (j + 1);

            printf("y[%d] = %d\n", i, y[i]);

            if (y[i] != expected)
                correct = 0;
        }

        if (correct)
            printf("\nResult verified successfully!\n");
        else
            printf("\nResult is incorrect!\n");
    }

    // Finish MPI
    MPI_Finalize();

    return 0;
}
