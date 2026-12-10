#ifndef PARTICLES_H
#define PARTICLES_H

#define G        1.0
#define REP      2.5e-5
#define DT       2.5e-4
#define MIN_DIST 1e-5
#define VIEW_HI  1.5
#define VIEW_LO  -0.5

typedef struct {
  double x, y, vx, vy, m;
} particle_t;

void init_particles(particle_t *parts, int n);
void update_vel(particle_t *parts, int pi, int n);
void update_pos(particle_t *p);
void hist_parts(particle_t *parts, int first, int last, unsigned int *hist, int hist_size);

#endif
