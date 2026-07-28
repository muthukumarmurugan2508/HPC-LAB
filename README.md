# HPC-LAB

OpenMP and Pthreads lab programs, plus unit tests for the logic they use.

## Layout

| Path | Contents |
| --- | --- |
| `*.c` (top level) | The lab programs (`main` + parallel regions), unchanged in behaviour |
| `src/` | Pure logic extracted from those programs so it can be tested |
| `tests/` | Unit tests, one file per module, using the tiny harness in `tests/test_util.h` |

| Module | Used by |
| --- | --- |
| `src/image_ops.c` | `Parallel_directive_in_OpenMp.c` |
| `src/vector_ops.c` | `Reduction clause in OpenMP.c` |
| `src/string_tasks.c` | `Pthreads_synchronisation_using_semaphore.c` |
| `src/text_filter.c` | `Synchronisation in openMP using atomic,critical directives and locks.c` |

## Building and testing

```sh
make test      # build and run all unit tests
make coverage  # rerun the tests with gcov and print per-module line coverage
make programs  # build the lab programs into build/
make clean
```

`make test` exits non-zero if any check fails.
