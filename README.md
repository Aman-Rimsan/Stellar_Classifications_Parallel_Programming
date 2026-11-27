# Stellar_Classifications_Parallel_Programming

## OpenMP Concepts
- barriers
- nowait
- parallel for
- reduction(:) (Ex: reduction(min:min) for min redshift)
- atomic variable
- critical region
- shared()
- private()
- schedule(static/dynamic/guided/auto)

## POSIX Thread Concepts
- pthread_create()
- pthread_exit()
- pthread_join()
- Use struct when creating pthread
- pthread_mutex_init() | pthread_mutex_lock() | pthread_mutex_unlock() | pthread_mutex_destroy()
- pthread_cond_wait() | pthread_cond_signal()