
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

  FILE *out = fopen("frames.bin", "wb");
  unsigned int header = hist_size;
  fwrite(&header, sizeof(unsigned int), 1, out);
  unsigned int *hist = malloc(hist_size * hist_size * sizeof(unsigned int));

  particle_t *parts = malloc(n * sizeof(particle_t));
  init_particles(parts, n);

  for(int i = 0; i < steps; i++){

    #pragma omp parallel for
    for(int j = 0; j < n; j++){
      update_vel(parts, j, n);
    }
    
    #pragma omp parallel for
    for(int j = 0; j < n; j++){
      update_pos(&(parts[j]));
    }
    
    if (i % hist_step == 0) {
      hist_parts(parts, 0, n, hist, hist_size);
      fwrite(hist, sizeof(unsigned int), hist_size * hist_size, out);
    }
  }

  fclose(out);
  free(hist);
  free(parts);
  
  return 0;

}
