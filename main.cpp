#include <mpi.h>
#include <iostream>
#include <vector>
#include <cstdlib>  // For std::rand and std::srand
#include <ctime>    // For std::time

const int DATA_SIZE = 100;     //total number of elements
const int RANGE = 10;  

/*   
    MPI_Scatter and MPI_Reduce were chosen for this assignment.
    - MPI_Scatter is used to distribute the initial data efficiently
    - MPI_Reduce is used for the core logic (aggregating local histograms)
*/


int main(int argc, char** argv){

    MPI_Init(&argc, &argv);

    int rank, size; 
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    //calculating how much data each processor gets
    int chunk_size = DATA_SIZE / size;

    //prepare vectors
    std::vector<int> global_data;  //only rank 0 will fill this 
    std::vector<int> local_data(chunk_size);  //every processor gets a small piece

    if(rank==0) {
        global_data.resize(DATA_SIZE);
        std::srand(std::time(0));
        std::cout <<"Rank 0: Generating data......." << std::endl;
        for (int i=0; i<DATA_SIZE; i++) {
            global_data[i] = std::rand() % RANGE;
        }
    }
    // master process (rank 0) allocates memory and fills the global array with random numbers.

    MPI_Scatter(global_data.data(), chunk_size, MPI_INT, local_data.data(), chunk_size, MPI_INT,0,MPI_COMM_WORLD);
   // distribute chunks of global_data from rank 0 to all processes

   
    int local_histogram[RANGE] = {0} ;
    //array of 10 zeros 
    for (int j =0; j < chunk_size; j++){
        local_histogram[local_data[j]]++;
    }

    int global_histogram[RANGE] = {0};

    MPI_Reduce(local_histogram, global_histogram, RANGE, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    // Combine all local histograms into global_histogram on rank 0

    if(rank==0){
        std::cout<<"-------HISTOGRAM RESULTS-------" << std::endl;
        for (int k=0; k<RANGE; k++){
            std::cout <<k<<":"<< global_histogram[k]<< std::endl;
        }
    }
    //print the global_histogram to the screen

    MPI_Finalize();

    return 0;
}
