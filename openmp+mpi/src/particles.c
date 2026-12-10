#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "particles.h"


void hist_parts(particle_t *parts, int first, int last, unsigned int *hist, int hist_size){
  memset(hist, 0, hist_size * hist_size * sizeof(unsigned int));
  for (int i = first; i < last; i++) {
    double fx = (parts[i].x - VIEW_LO) / (VIEW_HI - VIEW_LO);
    double fy = (parts[i].y - VIEW_LO) / (VIEW_HI - VIEW_LO);
    if (fx < 0 || fx >= 1 || fy < 0 || fy >= 1) continue;
    int cx = (int)(fx * hist_size);
    int cy = (int)(fy * hist_size);
    hist[cy * hist_size + cx]++;
  }
}

static void apply_force(particle_t *p1, particle_t *p2){
  double dx = p1->x - p2->x;
  double dy = p1->y - p2->y;
  double r2 = dx * dx + dy * dy + MIN_DIST;
  double att = (G * p2->m) / r2;
  double rep = (REP * p2->m) / (r2 * r2);
  double scale = (att - rep) / sqrt(r2);
  p1->vx -= scale * dx * DT;
  p1->vy -= scale * dy * DT;
}

void init_particles(particle_t *parts, int n){
  srand(42);
  for (int i = 0; i < n; i++) {
      parts[i].x = (double)rand() / RAND_MAX;
      parts[i].y = (double)rand() / RAND_MAX;
      parts[i].vx = 0.0;
      parts[i].vy = 0.0;
      parts[i].m = 1.0 / n;
  }
}

void update_vel(particle_t *parts, int pi, int n){
  particle_t* p = &(parts[pi]);
  for(int i = 0; i < n; i++){
    if(i == pi) continue;
    apply_force(p, &(parts[i]));
  }
}

void update_pos(particle_t *p){
  p->x += p->vx * DT;
  p->y += p->vy * DT;
}

