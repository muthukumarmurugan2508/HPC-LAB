# HPC-LAB

OpenMP and Pthreads lab programs, plus a small set of shared utilities in `common/`
so the same helpers are not re-implemented in every exercise.

## Build

```sh
make          # builds all programs into bin/
make clean
```

Each program is compiled with `-fopenmp -Icommon` and linked against the
`common/` sources.

## Shared utilities (`common/`)

| Module | Contents |
| --- | --- |
| `hpc_utils` | `hpc_prompt_int`, `hpc_xfopen`, matrix fill/print, vector fill helpers |
| `str_utils` | `hpc_random_string`, `hpc_reverse_string`, `hpc_is_palindrome`, `hpc_count_char` |
| `ring_buffer` | Bounded producer/consumer queue guarded by semaphores + a mutex (`hpc_ring_push` / `hpc_ring_pop`) |
| `omp_line_buffer` | Bounded line buffer guarded by an OpenMP lock (`hpc_line_buffer_push` / `hpc_line_buffer_try_pop`) |

## Programs

- `Parallel_directive_in_OpenMp.c` — `parallel for collapse(2)` over an image matrix
- `Reduction clause in OpenMP.c` — dot product with `reduction(+:...)`
- `Pthreads_synchronisation_using_semaphore.c` — server/worker string tasks over a semaphore-guarded ring buffer
- `Synchronisation in openMP using atomic,critical directives and locks.c` — producer/consumer word search using `atomic`, `critical` and OpenMP locks (reads `file1.txt`, `file2.txt`)
