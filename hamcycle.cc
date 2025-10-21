#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <mpi.h> 
#include "hamcycle.h"

using namespace std;

// shared global path for efficiency
int *path = NULL;

bool isValidStep(int n, int pos) {
   if (graph[path[pos-1]][n] == 0) {
      return false;
   }

   for (int i = 0; i < pos; i++) {
      if (path[i] == n)
         return false;
   }
   return true;
}

bool recursiveHam(int pos, int proc_rank, int num_procs) {
   // If all vertices are included in Hamiltonian Cycle
   if (pos == graphdim) {
      // can I get from end of path back to beginning?
      return(graph[path[pos-1]][ path[0]] == 1);  
   }
   
   // At pos==3, check if this process should continue based on sum of first 3 vertices
   if (pos == 3) {
      int sum = path[0] + path[1] + path[2];
      if (sum % num_procs != proc_rank) {
         return false;  // This process should not continue this path
      }
   }
   
   for (int n = 1; n < graphdim; n++) {
      if (isValidStep(n, pos)) { //Check if this vertex can be added to Hamiltonian Cycle
         path[pos] = n;
         //recurse to construct rest of the path
         if (recursiveHam (pos+1,proc_rank,num_procs) == true)
            return true;
         path[pos] = -1; //remove vertex if it doesn't lead to the solution
      }
   }
   return false;
}

void displaytheSolution() {
   cout<<"Hamiltonian Cycle Path: ";
   for (int i = 0; i < graphdim; i++)
      cout<<path[i]<<" ";
   cout<< path[0]<<endl;
}

void printMatrix() {
   for (int row=0; row < graphdim; ++row) {
      for (int col=0; col < graphdim; ++col) {
         if (graph[row][col])
            cout << row << " <--> " << col << endl;
      }
   }
}

bool hamCycle() {
   path = new int[graphdim];
   for (int i = 0; i < graphdim; i++) {
      path[i] = -1;
   }
   
   // Put vertex 0 as the first vertex in the path
   path[0] = 0;
   if (debug) printMatrix();

   bool found = recursiveHam(1, proc_rank, num_procs);
   
   // Non-rank 0 processes send their results to rank 0
   if (proc_rank != 0) {
      // Send path and result status
      MPI_Send(&found, 1, MPI_C_BOOL, 0, 0, MPI_COMM_WORLD);
      MPI_Send(path, graphdim, MPI_INT, 0, 1, MPI_COMM_WORLD);
   } 
   // Rank 0 receives and prints all results
   else {
      // First print rank 0's own result
      cout << proc_rank << "/" << num_procs << ": ";
      if (found) {
         displaytheSolution();
      } else {
         cout << "Hamiltonian Cycle does not exist" << endl;
      }
      
      // Then receive and print results from other processes
      for (int i = 1; i < num_procs; i++) {
         bool proc_found;
         int received_path[graphdim];
         
         // Receive result status and path
         MPI_Recv(&proc_found, 1, MPI_C_BOOL, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
         MPI_Recv(received_path, graphdim, MPI_INT, i, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
         
         // Store the received path temporarily
         int temp_path[graphdim];
         for (int j = 0; j < graphdim; j++) {
            temp_path[j] = path[j];
            path[j] = received_path[j];
         }
         
         // Print result for this process
         cout << i << "/" << num_procs << ": ";
         if (proc_found) {
            displaytheSolution();
         } else {
            cout << "Hamiltonian Cycle does not exist" << endl;
         }
         
         // Restore original path
         for (int j = 0; j < graphdim; j++) {
            path[j] = temp_path[j];
         }
      }
   }

   // Clean up
   delete[] path;
   return found;
}