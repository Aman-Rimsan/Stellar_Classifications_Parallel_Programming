#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>

#define MAX_STELLAR_BODIES 100000
#define CLASSES 3
#define BINS 6

typedef struct {
    long long id;
    char class[10];
    double value;
} StellarBody;

typedef struct {
    int bins[BINS];
    int total;
    double min, max;
} Stats;

static const char *names[] = {"GALAXY", "STAR", "QSO"};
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
        if (strcmp(bodies[i].class, class) == 0 && bodies[i].value < min && bodies[i].value >= 0) {
            min = bodies[i].value;
        }
    }
    return min;
}

int main() {
    FILE *file = fopen("star_classification_test.csv", "r");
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

    for (int i = 0; i < count; i++) {
        printf("ID: %lld, Class: %s, Value: %g\n", 
               bodies[i].id, 
               bodies[i].class, 
               bodies[i].value);
    }

    free(bodies);
    return EXIT_SUCCESS;
}
