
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

int main(int argc, char *argv[])
{
    int rank, size;
    int local_data[3];
    int recv_buf[3];
    int peer;
    MPI_Status status;

    // Start MPI
    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    // Get process information
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank), rank);
    check(MPI_Comm_size(MPI_COMM_WORLD, &size), rank);

    if (size != 3)
    {
        if (rank == 0)
            printf("Please run this program with 3 processes.\n");

        MPI_Finalize();
        return 0;
    }

    // Prepare local data and receive buffer
    for (int i = 0; i < size; i++)
    {
        local_data[i] = rank * 10 + i;
        recv_buf[i] = -1;
    }

    // Exchange data with every other process
    for (peer = 0; peer < size; peer++)
    {
        if (peer == rank)
            continue;

        if (rank < peer)
        {
            // Lower rank sends first, then receives
            check(MPI_Send(&local_data[peer], 1, MPI_INT,
                           peer, 10, MPI_COMM_WORLD), rank);

            check(MPI_Recv(&recv_buf[peer], 1, MPI_INT,
                           peer, 10, MPI_COMM_WORLD, &status), rank);
        }
        else
        {
            // Higher rank receives first, then sends
            check(MPI_Recv(&recv_buf[peer], 1, MPI_INT,
                           peer, 10, MPI_COMM_WORLD, &status), rank);

            check(MPI_Send(&local_data[peer], 1, MPI_INT,
                           peer, 10, MPI_COMM_WORLD), rank);
        }
    }

    // Display received data
    printf("Process %d received: [", rank);

    for (int i = 0; i < size; i++)
    {
        printf("%d", recv_buf[i]);

        if (i < size - 1)
            printf(", ");
    }

    printf("]\n");

    // Finish MPI
    MPI_Finalize();

    return 0;
}
