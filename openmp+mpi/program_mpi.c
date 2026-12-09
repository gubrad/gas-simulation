
#include "mpi/mpi.h"
#include <omp.h>

#include <stdlib.h>
#include <stdio.h>

#include "particles.h"

int main(int argc, char *argv[]){
  
  int n         = argc > 1 ? atoi(argv[1]) : 2000;
  int steps     = argc > 2 ? atoi(argv[2]) : 2000;
  int hist_size = argc > 3 ? atoi(argv[3]) : 256;
  int hist_step = argc > 4 ? atoi(argv[4]) : 10;

  int numprocs, rank, namelen;
  char processor_name[MPI_MAX_PROCESSOR_NAME];

  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Get_processor_name(processor_name, &namelen);


  int *counts = malloc(numprocs * sizeof(int));
  int *displs = malloc(numprocs * sizeof(int));
  for (int r = 0; r < numprocs; r++) {
    int f = r * n / numprocs;
    int l = (r + 1) * n / numprocs;
    counts[r] = (l - f) * sizeof(particle_t);
    displs[r] = f * sizeof(particle_t);
  }
  int first = rank * n / numprocs;
  int last  = (rank + 1) * n / numprocs;

  FILE *out = NULL;
  if(rank == 0){
    out = fopen("frames.bin", "wb");
    unsigned int header = hist_size;
    fwrite(&header, sizeof(unsigned int), 1, out);
  }

  unsigned int *local_hist = malloc(hist_size * hist_size * sizeof(unsigned int));
  unsigned int *hist = malloc(hist_size * hist_size * sizeof(unsigned int));

  particle_t *parts = malloc(n * sizeof(particle_t));
  if(rank == 0) init_particles(parts, n);
  MPI_Bcast(parts, n * sizeof(particle_t), MPI_BYTE, 0, MPI_COMM_WORLD);
  

  for(int i = 0; i < steps; i++){

    #pragma omp parallel for
    for(int j = first; j < last; j++){
      update_vel(parts, j, n);
    }
    
    #pragma omp parallel for
    for(int j = first; j < last; j++){
      update_pos(&(parts[j]));
    }

    MPI_Allgatherv(MPI_IN_PLACE, 0, MPI_DATATYPE_NULL, parts, counts, displs, MPI_BYTE, MPI_COMM_WORLD);
    
    if (i % hist_step == 0) {
      hist_parts(parts, first, last, local_hist, hist_size);

      MPI_Reduce(local_hist, hist, hist_size * hist_size, MPI_UNSIGNED, MPI_SUM, 0, MPI_COMM_WORLD);
      if (rank == 0) fwrite(hist, sizeof(unsigned int), hist_size * hist_size, out);
      
    }
  }

  if(rank == 0) fclose(out);

  free(local_hist);
  free(hist);
  free(parts);
  free(counts);
  free(displs);

  MPI_Finalize();

  return 0;

}
