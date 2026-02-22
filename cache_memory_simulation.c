#include <stdio.h>

#define CACHE_SIZE 8

int cache[CACHE_SIZE];
int valid[CACHE_SIZE];

int hits = 0, misses = 0;
int total_accesses = 0;

/* Initialize cache */
void initializeCache() {
    for (int i = 0; i < CACHE_SIZE; i++) {
        cache[i] = -1;
        valid[i] = 0;
    }
}

/* Access memory address */
void accessMemory(int address) {
    int index = address % CACHE_SIZE;
    total_accesses++;

    if (valid[index] && cache[index] == address) {
        hits++;
        printf("Cache HIT at line %d\n", index);
    } else {
        misses++;
        cache[index] = address;
        valid[index] = 1;
        printf("Cache MISS! Loaded address %d into line %d\n", address, index);
    }
}

/* Display cache content */
void displayCache() {
    printf("\nCache Content:\n");
    printf("Line\tValid\tData\n");
    for (int i = 0; i < CACHE_SIZE; i++) {
        printf("%d\t%d\t%d\n", i, valid[i], cache[i]);
    }
}

/* Display statistics */
void displayStatistics() {
    float hit_rate = 0, miss_rate = 0;

    if (total_accesses > 0) {
        hit_rate = (float)hits / total_accesses * 100;
        miss_rate = (float)misses / total_accesses * 100;
    }

    printf("\n--- Cache Performance Analysis ---\n");
    printf("Total Accesses : %d\n", total_accesses);
    printf("Cache Hits     : %d\n", hits);
    printf("Cache Misses   : %d\n", misses);
    printf("Hit Rate       : %.2f%%\n", hit_rate);
    printf("Miss Rate      : %.2f%%\n", miss_rate);
}

/* Write output to file for website visualization */
void writeToFile() {
    float hit_rate = 0, miss_rate = 0;

    if (total_accesses > 0) {
        hit_rate = (float)hits / total_accesses * 100;
        miss_rate = (float)misses / total_accesses * 100;
    }

    FILE *fp = fopen("output.txt", "w");

    if (fp == NULL) {
        printf("Error writing to file.\n");
        return;
    }

    fprintf(fp, "CACHE MEMORY SIMULATION RESULTS\n");
    fprintf(fp, "-------------------------------\n");
    fprintf(fp, "Total Memory Accesses : %d\n", total_accesses);
    fprintf(fp, "Cache Hits            : %d\n", hits);
    fprintf(fp, "Cache Misses          : %d\n", misses);
    fprintf(fp, "Hit Rate              : %.2f%%\n", hit_rate);
    fprintf(fp, "Miss Rate             : %.2f%%\n", miss_rate);

    fclose(fp);
    printf("\nResults written to output.txt for GUI visualization.\n");
}

int main() {
    int choice, address;

    initializeCache();

    while (1) {
        printf("\n------ Cache Memory Simulator ------\n");
        printf("1. Enter Memory Address\n");
        printf("2. Display Cache Content\n");
        printf("3. Display Performance Analysis\n");
        printf("4. Save Output for Website\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter memory address: ");
                scanf("%d", &address);
                accessMemory(address);
                break;

            case 2:
                displayCache();
                break;

            case 3:
                displayStatistics();
                break;

            case 4:
                writeToFile();
                break;

            case 5:
                printf("Exiting Cache Simulator.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}