CC      = mpicc
CFLAGS  = -g -std=c99 -pedantic -Wall -fopenmp
LDFLAGS = -fopenmp
LDLIBS  = -lm


N         = 4000
STEPS     = 2000
HIST_SIZE = 512
HIST_STEP = 10
ARGS      = $(strip $(N)) $(strip $(STEPS)) $(strip $(HIST_SIZE)) $(strip $(HIST_STEP))

PROCS   = 3
THREADS = 12

MPI_OPTIONS = --bind-to none -x OMP_NUM_THREADS=$(strip $(THREADS)) --host localhost:$(strip $(PROCS)) -np $(strip $(PROCS))

PROGRAMS = program_serial program_omp program_mpi

FRAMES = frames.bin

.PHONY: all run run-serial run-omp run-mpi clean

all: $(PROGRAMS)

program_serial: program_serial.o particles.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

program_omp: program_omp.o particles.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

program_mpi: program_mpi.o particles.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

particles.o: particles.c particles.h
	$(CC) $(CFLAGS) -c -o $@ $<

program_serial.o: program_serial.c particles.h
	$(CC) $(CFLAGS) -c -o $@ $<

program_omp.o: program_omp.c particles.h
	$(CC) $(CFLAGS) -c -o $@ $<

program_mpi.o: program_mpi.c particles.h
	$(CC) $(CFLAGS) -c -o $@ $<

run-serial: program_serial
	./program_serial $(ARGS)

run-omp: program_omp
	OMP_NUM_THREADS=$(strip $(THREADS)) ./program_omp $(ARGS)

run-mpi: program_mpi
	mpirun $(MPI_OPTIONS) ./program_mpi $(ARGS)

run: run-mpi

gif: $(FRAMES)
	python3 hist_gif.py

clean:
	rm -f *.o $(PROGRAMS)
