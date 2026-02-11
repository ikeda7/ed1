#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_FIELDS 16

void close_files(FILE *csvFile, FILE *binFile) {
    if (csvFile) fclose(csvFile);
    if (binFile) fclose(binFile);
}

void process_line(char *line, GameData *game) {
    char *field;
    char *fields[NUM_FIELDS];
    int i = 0;

    field = strtok(line, ",");
    while (field != NULL) {
        fields[i++] = field;
        field = strtok(NULL, ",");
    }

    strncpy(game->id, fields[0], MAX_FIELD_LENGTH - 1);
    // Similar for other fields...
}

int main() {
    FILE *csvFile = fopen("campeonatobrasileiro.csv", "r");
    if (csvFile == NULL) {
        printf("Erro ao abrir o arquivo CSV.\n");
        return 1;
    }

    FILE *binFile = fopen("dados.bin", "wb");
    if (binFile == NULL) {
        printf("Erro ao criar o arquivo binário.\n");
        close_files(csvFile, NULL);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, MAX_LINE_LENGTH, csvFile);

    int count = 0;
    int batchCount = 0;
    GameData batch[BATCH_SIZE];

    while (fgets(line, MAX_LINE_LENGTH, csvFile) != NULL) {
        GameData game;
        process_line(line, &game);

        batch[batchCount++] = game;
        if (batchCount == BATCH_SIZE) {
            size_t written = fwrite(batch, sizeof(GameData), batchCount, binFile);
            if (written != BATCH_SIZE) {
                // Handle write error
            }
            batchCount = 0;
        }
        count++;
    }

    if (batchCount > 0) {
        size_t written = fwrite(batch, sizeof(GameData), batchCount, binFile);
        if (written != batchCount) {
            // Handle write error
        }
    }

    close_files(csvFile, binFile);
    printf("Total de IDs processados: %d\n", count);

    return 0;
}
