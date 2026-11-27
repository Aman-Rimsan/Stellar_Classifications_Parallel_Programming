#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STELLAR_BODIES 100000

typedef struct {
    long long id;
    char class[10];
    double value;
} StellarBody;

int main() {
    FILE *file = fopen("star_classification_test.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    
    StellarBody *stellar_bodies = malloc(MAX_STELLAR_BODIES * sizeof(StellarBody));
    if (stellar_bodies == NULL) {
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
        char *col2 = strtok(NULL, ",\""); // Strips surrounding quotes from class
        char *col3 = strtok(NULL, ",");

        if (col1 != NULL && col2 != NULL && col3 != NULL) {
            stellar_bodies[count].id = atoll(col1);
            strncpy(stellar_bodies[count].class, col2, sizeof(stellar_bodies[count].class) - 1);
            stellar_bodies[count].class[sizeof(stellar_bodies[count].class) - 1] = '\0';
            stellar_bodies[count].value = atof(col3);
            count++;
        }
    }
    fclose(file);

    printf("Read %d stellar bodies from the file.\n", count);

    for (int i = 0; i < count; i++) {
        printf("ID: %lld, Class: %s, Value: %g\n", 
               stellar_bodies[i].id, 
               stellar_bodies[i].class, 
               stellar_bodies[i].value);
    }

    free(stellar_bodies);
    return EXIT_SUCCESS;
}
