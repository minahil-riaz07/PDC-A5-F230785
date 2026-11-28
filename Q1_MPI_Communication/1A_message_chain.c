
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

/* Checks MPI errors and stops all processes if an MPI operation fails. */
void check_mpi(int result, const char *operation, int rank)
{
    if (result != MPI_SUCCESS)
    {
        char error_message[MPI_MAX_ERROR_STRING];
        int error_length = 0;

        /* Converts the MPI error code into a readable message. */
        MPI_Error_string(result, error_message, &error_length);

        fprintf(stderr, "Process %d: %s failed: %s\n",
                rank, operation, error_message);

        /* Stops all processes to prevent other ranks from waiting forever. */
        MPI_Abort(MPI_COMM_WORLD, result);
    }
}

int main(int argc, char *argv[])
{
    int rank, size;
    int x;
    int result;

    /* Initializes the MPI environment for all processes. */
    result = MPI_Init(&argc, &argv);

    if (result != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI initialization failed.\n");
        return EXIT_FAILURE;
    }

    /* Makes MPI communication errors return error codes for checking. */
    check_mpi(MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN),
              "MPI_Comm_set_errhandler", -1);

    /* Gets the rank (unique ID) of the current process. */
    check_mpi(MPI_Comm_rank(MPI_COMM_WORLD, &rank),
              "MPI_Comm_rank", -1);

    /* Gets the total number of processes. */
    check_mpi(MPI_Comm_size(MPI_COMM_WORLD, &size),
              "MPI_Comm_size", rank);

    /* The assignment requires exactly four MPI processes. */
    if (size != 4)
    {
        if (rank == 0)
            fprintf(stderr, "Error: Run this program with exactly 4 processes.\n");

        /* Finishes the MPI environment when the process count is incorrect. */
        result = MPI_Finalize();
        return (result == MPI_SUCCESS) ? EXIT_FAILURE : EXIT_FAILURE;
    }

    MPI_Status status;

    if (rank == 0)
    {
        /* Process 0 initializes the original integer. */
        x = 42;

        /* Sends 42 to Process 1 using tag 10. */
        check_mpi(MPI_Send(&x, 1, MPI_INT, 1, 10, MPI_COMM_WORLD),
                  "MPI_Send", rank);

        printf("Process 0: Initialized %d and sent %d to Process 1\n", x, x);
    }
    else if (rank == 1)
    {
        /* Receives the integer from Process 0 using matching tag 10. */
        check_mpi(MPI_Recv(&x, 1, MPI_INT, 0, 10, MPI_COMM_WORLD, &status),
                  "MPI_Recv", rank);

        int received = x;
        x = x * 2;

        /* Sends the doubled value to Process 2 using tag 20. */
        check_mpi(MPI_Send(&x, 1, MPI_INT, 2, 20, MPI_COMM_WORLD),
                  "MPI_Send", rank);

        printf("Process 1: Received %d from Process 0, doubled it to %d, sent %d to Process 2\n",
               received, x, x);
    }
    else if (rank == 2)
    {
        /* Receives the integer from Process 1 using matching tag 20. */
        check_mpi(MPI_Recv(&x, 1, MPI_INT, 1, 20, MPI_COMM_WORLD, &status),
                  "MPI_Recv", rank);

        int received = x;
        x = x + 10;

        /* Sends the updated value to Process 3 using tag 30. */
        check_mpi(MPI_Send(&x, 1, MPI_INT, 3, 30, MPI_COMM_WORLD),
                  "MPI_Send", rank);

        printf("Process 2: Received %d from Process 1, added 10 to get %d, sent %d to Process 3\n",
               received, x, x);
    }
    else if (rank == 3)
    {
        /* Receives the final integer from Process 2 using matching tag 30. */
        check_mpi(MPI_Recv(&x, 1, MPI_INT, 2, 30, MPI_COMM_WORLD, &status),
                  "MPI_Recv", rank);

        printf("Process 3: Received %d from Process 2. Final value = %d\n", x, x);
    }

    /* Finalizes the MPI environment after communication is complete. */
    result = MPI_Finalize();

    if (result != MPI_SUCCESS)
    {
        fprintf(stderr, "Process %d: MPI_Finalize failed.\n", rank);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
