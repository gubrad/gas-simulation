CC      = mpicc
CFLAGS  = -O2 -g -std=c99 -pedantic -Wall -fopenmp
LDFLAGS = -fopenmp
LDLIBS  = -lm


N         = 1000
STEPS     = 2000
HIST_SIZE = 512
HIST_STEP = 10
ARGS      = $(strip $(N)) $(strip $(STEPS)) $(strip $(HIST_SIZE)) $(strip $(HIST_STEP))

PROCS   = 4
THREADS = 4

MPI_OPTIONS = --bind-to none -x OMP_NUM_THREADS=$(strip $(THREADS)) --host localhost:$(strip $(PROCS)) -np $(strip $(PROCS))

SRC = src
BIN = bin

PROGRAMS = $(BIN)/program_serial $(BIN)/program_omp $(BIN)/program_mpi

FRAMES = frames.bin

.PHONY: all run run-serial run-omp run-mpi gif clean

all: $(PROGRAMS)

$(BIN):
	mkdir -p $(BIN)

$(BIN)/program_serial: $(BIN)/program_serial.o $(BIN)/particles.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BIN)/program_omp: $(BIN)/program_omp.o $(BIN)/particles.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BIN)/program_mpi: $(BIN)/program_mpi.o $(BIN)/particles.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BIN)/particles.o: $(SRC)/particles.c $(SRC)/particles.h | $(BIN)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BIN)/program_serial.o: $(SRC)/program_serial.c $(SRC)/particles.h | $(BIN)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BIN)/program_omp.o: $(SRC)/program_omp.c $(SRC)/particles.h | $(BIN)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BIN)/program_mpi.o: $(SRC)/program_mpi.c $(SRC)/particles.h | $(BIN)
	$(CC) $(CFLAGS) -c -o $@ $<

run-serial: $(BIN)/program_serial
	./$(BIN)/program_serial $(ARGS)

run-omp: $(BIN)/program_omp
	OMP_NUM_THREADS=$(strip $(THREADS)) ./$(BIN)/program_omp $(ARGS)

run-mpi: $(BIN)/program_mpi
	mpirun $(MPI_OPTIONS) ./$(BIN)/program_mpi $(ARGS)

run: run-mpi

gif: $(FRAMES)
	python3 tools/hist_gif.py

clean:
	rm -f $(BIN)/*.o $(PROGRAMS)
