CC      := gcc
CFLAGS  := -Wall -Wextra -O2 -fopenmp -Icommon
LDLIBS  := -lpthread

COMMON_SRC := common/hpc_utils.c common/str_utils.c common/ring_buffer.c common/omp_line_buffer.c

BINARIES := \
	bin/parallel_directive \
	bin/reduction_clause \
	bin/pthreads_semaphore \
	bin/openmp_sync

all: $(BINARIES)

bin:
	mkdir -p bin

bin/parallel_directive: Parallel_directive_in_OpenMp.c $(COMMON_SRC) | bin
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

bin/reduction_clause: Reduction\ clause\ in\ OpenMP.c $(COMMON_SRC) | bin
	$(CC) $(CFLAGS) -o $@ "Reduction clause in OpenMP.c" $(COMMON_SRC) $(LDLIBS)

bin/pthreads_semaphore: Pthreads_synchronisation_using_semaphore.c $(COMMON_SRC) | bin
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

bin/openmp_sync: Synchronisation\ in\ openMP\ using\ atomic,critical\ directives\ and\ locks.c $(COMMON_SRC) | bin
	$(CC) $(CFLAGS) -o $@ "Synchronisation in openMP using atomic,critical directives and locks.c" $(COMMON_SRC) $(LDLIBS)

clean:
	rm -rf bin

.PHONY: all clean
