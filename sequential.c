#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <omp.h>

#define MAX_STELLAR_BODIES 100000
#define CLASSES 3
#define BINS 6

typedef struct {
    long long id;
    char class[10];
    double value;
} StellarBody;

static const char *labels[] = {"Negative redshift", "[0, 0.4]", "(0.4, 0.8]", "(0.8, 1.2]", "(1.2, 1.6]", "Greater than 1.6"};

void count_redshifts(StellarBody *bodies, int count, char* class, int *bins){
    for (int i = 0; i < count; i++) {
        if (strcmp(bodies[i].class, class) == 0) {
            double value = bodies[i].value;
            if (value < 0) {
                bins[0]++;
            } else if (value <= 0.4) {
                bins[1]++;
            } else if (value <= 0.8) {
                bins[2]++;
            } else if (value <= 1.2) {
                bins[3]++;
            } else if (value <= 1.6) {
                bins[4]++;
            } else {
                bins[5]++;
            }
        }
    }
}

double min_redshift(StellarBody *bodies, int count, char* class) {
    double min = DBL_MAX;
    for (int i = 0; i < count; i++) {
        if (strcmp(bodies[i].class, class) == 0 && bodies[i].value < min) {
            min = bodies[i].value;
        }
    }
    return min;
}

double max_redshift(StellarBody *bodies, int count, char* class) {
    double max = -DBL_MAX;
    for (int i = 0; i < count; i++) {
        if (strcmp(bodies[i].class, class) == 0 && bodies[i].value > max) {
            max = bodies[i].value;
        }
    }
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

    printf("Number of threads: 1\n");
  printf("Data set size: %d\n", MAX_STELLAR_BODIES);
  printf("""---------------------------------------------------------------"
         "----------------\n");

    for (int i = 0; i < CLASSES; i++) {
        print_results(classes[i], bins[i], min[i], max[i]);
    }

    printf("Execution time: %g seconds\n", end - start);

    free(bodies);
    return EXIT_SUCCESS;
}
