#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <omp.h>
#include <pthread.h>

#define CLASSES 3
#define BINS 6
// Control how much of the dataset is read in. 100000 is the full dataset
#define MAX_STELLAR_BODIES 100000
// Control how many threads to use
#define NUM_THREADS 4

typedef struct {
    long long id;
    char class[10];
    double value;
} StellarBody;

static const char *labels[] = {"Negative redshift", "[0, 0.4]", "(0.4, 0.8]", "(0.8, 1.2]", "(1.2, 1.6]", "Greater than 1.6"};

typedef struct {
    StellarBody *bodies;
    int start, end;
    char *class;
    int *bins;
    double *min, *max;
} ThreadData;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *count_worker(void *arg) {
    ThreadData *data = arg;
    int local_bins[BINS] = {0};

    for (int i = data->start; i < data->end; i++) {
        if (strcmp(data->bodies[i].class, data->class) == 0) {
            double value = data->bodies[i].value;
            if (value < 0) {
                local_bins[0]++;
            } else if (value <= 0.4) {
                local_bins[1]++;
            } else if (value <= 0.8) {
                local_bins[2]++;
            } else if (value <= 1.2) {
                local_bins[3]++;
            } else if (value <= 1.6) {
                local_bins[4]++;
            } else {
                local_bins[5]++;
            }
        }
    }

    pthread_mutex_lock(&mutex);
    for (int b = 0; b < BINS; b++) {
        data->bins[b] += local_bins[b];
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void *min_worker(void *arg) {
    ThreadData *data = arg;
    double local_min = DBL_MAX;

    for (int i = data->start; i < data->end; i++) {
        if (strcmp(data->bodies[i].class, data->class) == 0 &&
            data->bodies[i].value < local_min) {
            local_min = data->bodies[i].value;
        }
    }

    pthread_mutex_lock(&mutex);
    if (local_min < *data->min) {
        *data->min = local_min;
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void *max_worker(void *arg) {
    ThreadData *data = arg;
    double local_max = -DBL_MAX;

    for (int i = data->start; i < data->end; i++) {
        if (strcmp(data->bodies[i].class, data->class) == 0 &&
            data->bodies[i].value > local_max) {
            local_max = data->bodies[i].value;
        }
    }

    pthread_mutex_lock(&mutex);
    if (local_max > *data->max) {
        *data->max = local_max;
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void run_threads(StellarBody *bodies, int count, char *class,
                 int *bins, double *min, double *max,
                 void *(*worker)(void *)) {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].bodies = bodies;
        data[i].class = class;
        data[i].start = count * i / NUM_THREADS;
        data[i].end = count * (i + 1) / NUM_THREADS;
        data[i].bins = bins;
        data[i].min = min;
        data[i].max = max;

        if (pthread_create(&threads[i], NULL, worker, &data[i]) != 0) {
            fprintf(stderr, "Thread creation failed.\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Thread join failed.\n");
            exit(EXIT_FAILURE);
        }
    }
}

void count_redshifts(StellarBody *bodies, int count, char *class, int *bins) {
    run_threads(bodies, count, class, bins, NULL, NULL, count_worker);
}

double min_redshift(StellarBody *bodies, int count, char *class) {
    double min = DBL_MAX;
    run_threads(bodies, count, class, NULL, &min, NULL, min_worker);
    return min;
}

double max_redshift(StellarBody *bodies, int count, char *class) {
    double max = -DBL_MAX;
    run_threads(bodies, count, class, NULL, NULL, &max, max_worker);
    return max;
}

double redshift_to_velocity(double z) {
    const double c = 299792.458;
    return c * (((1 + z) * (1 + z) - 1) / ((1 + z) * (1 + z) + 1));
}

void print_results(char *class, int *bins, double min, double max) {
    printf("Class: %s\n", class);
    for (int i = 0; i < BINS; i++) {
        printf("%s: %d\n", labels[i], bins[i]);
    }
    printf("Minimum Redshift: %g, Equivalent Doppler Velocity: %g km/s\n", min, redshift_to_velocity(min));
    printf("Maximum Redshift: %g, Equivalent Doppler Velocity: %g km/s\n", max, redshift_to_velocity(max));
    printf("---------------------------------------------------------------------------\n");
}

int main() {
    FILE *file = fopen("star_classification.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    StellarBody *bodies = malloc(MAX_STELLAR_BODIES * sizeof(StellarBody));
    if (bodies == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    int count = 0;
    char line[256];
    int line_number = 0;

    while (fgets(line, sizeof(line), file) != NULL && count < MAX_STELLAR_BODIES) {
        line_number++;

        if (line_number == 1) {
            continue;
        }

        char *col1 = strtok(line, ",");
        char *col2 = strtok(NULL, ",\"");
        char *col3 = strtok(NULL, ",");

        if (col1 != NULL && col2 != NULL && col3 != NULL) {
            bodies[count].id = atoll(col1);
            strncpy(bodies[count].class, col2, sizeof(bodies[count].class) - 1);
            bodies[count].class[sizeof(bodies[count].class) - 1] = '\0';
            bodies[count].value = atof(col3);
            count++;
        }
    }
    fclose(file);

    printf("Read %d stellar bodies from the file.\n", count);

    char *classes[] = {"GALAXY", "STAR", "QSO"};
    int bins[CLASSES][BINS] = {0};
    double min[CLASSES];
    double max[CLASSES];

    double start = omp_get_wtime();

    for (int i = 0; i < CLASSES; i++) {
        min[i] = min_redshift(bodies, count, classes[i]);
        max[i] = max_redshift(bodies, count, classes[i]);
        count_redshifts(bodies, count, classes[i], bins[i]);
    }

    double end = omp_get_wtime();

    printf("Number of threads: %d\n", NUM_THREADS);
  printf("Data set size: %d\n", MAX_STELLAR_BODIES);
  printf("""---------------------------------------------------------------"
         "----------------\n");

    for (int i = 0; i < CLASSES; i++) {
        print_results(classes[i], bins[i], min[i], max[i]);
    }

    printf("Execution time: %g seconds\n", end - start);

    pthread_mutex_destroy(&mutex);
    free(bodies);
    return EXIT_SUCCESS;
}