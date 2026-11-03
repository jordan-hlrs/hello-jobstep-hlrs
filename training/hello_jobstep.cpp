/**********************************************************
"Hello World"-type program to test process and thread
placement (CPU-only version for the training cluster).

Based on hello_jobstep by Tom Papatheodore
**********************************************************/

#include <stdio.h>
#include <mpi.h>
#include <sched.h>
#include <omp.h>

int main(int argc, char *argv[]){

    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    char name[MPI_MAX_PROCESSOR_NAME];
    int resultlength;
    MPI_Get_processor_name(name, &resultlength);

    #pragma omp parallel
    {
        int thread_id = omp_get_thread_num();
        int hwthread  = sched_getcpu();

        #pragma omp critical
        printf("MPI %03d - OMP %03d - HWT %03d - Node %s\n",
               rank, thread_id, hwthread, name);
    }

    MPI_Finalize();

    return 0;
}
