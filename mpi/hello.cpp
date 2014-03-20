// MPI hello world between two processes
// Process 1 sends "hello world" to process 0, which checks that it arrived intact.
// Input: none. Output: whether the message arrived, printed by process 0.
// Needs an MPI library (Open MPI or MPICH): mpicxx hello.cpp -o hello && mpirun -np 2 ./hello

#include <mpi.h>
#include <iostream>
#include <cstring>
#define TAG_PI 100
using namespace std;

int main (int argc, char* argv[]){

    char msg[20], smsg[20];
    int size, rank, src, dest, tag;
    MPI_Status status;
    
    MPI_Init(&argc, &argv);
    
    
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if(size != 2){
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }
    src = 1;
    dest = 0;
    tag = 999;
    
    if(rank == src){
        strcpy(msg, "hello world");
        MPI_Send(msg, 12, MPI_BYTE, dest, tag, MPI_COMM_WORLD);
    } else  {
        MPI_Recv(smsg, 12, MPI_BYTE, src, tag, MPI_COMM_WORLD, &status);
        if(strcmp(smsg, "hello world"))
            cout<<"Message is wrong!"<<endl;
        else
            cout<<"Message "<<smsg<<" is ok"<<endl;
    }
    
    MPI_Finalize();
    return 0;
    
}
