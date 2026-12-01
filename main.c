#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_SIZE 5
#define MAX_SIZE 40   /* our own limit so the map fits on screen */

typedef enum { EMPTY, SNAKE, FOOD, OBSTACLE } Cell;

/* Ask repeatedly until the user enters a valid size. */
int readSize(const char *name)
{
    int value, result, c;
    while (1) {
        printf("Enter map %s (%d-%d): ", name, MIN_SIZE, MAX_SIZE);
        result = scanf("%d", &value);
        if (result == EOF) exit(EXIT_FAILURE);
        while ((c = getchar()) != '\n' && c != EOF) { } /* discard rest of line */
        if (result == 1 && value >= MIN_SIZE && value <= MAX_SIZE) return value;
        printf("Invalid input.\n");
    }
}

void freeMap(Cell **map, int height)
{
    for (int y = 0; y < height; y++) free(map[y]);
    free(map);
}

/* Allocate a height x width grid. Access cells as map[y][x]. */
Cell **createMap(int width, int height)
{
    Cell **map = malloc(height * sizeof *map);
    if (map == NULL) return NULL;
    for (int y = 0; y < height; y++) {
        map[y] = malloc(width * sizeof *map[y]);
        if (map[y] == NULL) {
            freeMap(map, y); /* free only the rows already allocated */
            return NULL;
        }
        for (int x = 0; x < width; x++) map[y][x] = EMPTY;
    }
    return map;
}

/* Put an item on a random empty cell (the map must have one). */
void placeRandom(Cell **map, int width, int height, Cell item)
{
    int x, y;
    do {
        x = rand() % width;
        y = rand() % height;
    } while (map[y][x] != EMPTY);
    map[y][x] = item;
}

void printBorder(int width)
{
    printf("+");
    for (int x = 0; x < width; x++) printf("-");
    printf("+\n");
}

void printMap(Cell **map, int width, int height)
{
    const char symbols[] = { ' ', 'O', '*', '#' }; /* same order as Cell */
    printBorder(width);
    for (int y = 0; y < height; y++) {
        printf("|");
        for (int x = 0; x < width; x++) printf("%c", symbols[map[y][x]]);
        printf("|\n");
    }
    printBorder(width);
}

int main(void)
{
    srand((unsigned)time(NULL)); /* seed once so each run differs */
    int width = readSize("width");
    int height = readSize("length");

    Cell **map = createMap(width, height);
    if (map == NULL) return EXIT_FAILURE;

    map[height / 2][width / 2] = SNAKE;
    for (int i = 0; i < width * height / 20; i++)
        placeRandom(map, width, height, OBSTACLE);
    placeRandom(map, width, height, FOOD);

    printMap(map, width, height);
    freeMap(map, height);
    return 0;
}