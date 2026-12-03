#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/param.h>

#define MAX_NUM 1000

char data[] = {
#embed "input"
};

char **map;

int test_square(int x1, int y1, int x2, int y2, char **map, int width) {
    int x3 = x2 - (y2 - y1);
    int y3 = y2 + (x2 - x1);
    int x4 = x3 + (x1 - x2);
    int y4 = y3 + (y1 - y2);

    if(MAX(MAX(y1, y2), MAX(y3, y4)) >= width) return 0;
    if(MIN(MIN(y1, y2), MIN(y3, y4)) < 0) return 0;
    if(MAX(MAX(x1, x2), MAX(x3, x4)) >= width) return 0;
    if(MIN(MIN(x1, x2), MIN(x3, x4)) < 0) return 0;

    if(map[y2][x2] == '#' && map[y3][x3] == '#' && map[y4][x4] == '#') {
        return 1;
    }

    return 0;
}

int count_squares_rotate(int x, int y, char **map) {
    int width = strlen(map[0]);
    int squares = 0;
    for(int pos_x = x + 1; pos_x < width; pos_x += 1) {
        for(int pos_y = y; pos_y < width; pos_y += 1) {
            if(map[pos_y][pos_x] == '#') {
                squares += test_square(x, y, pos_x, pos_y, map, width);
            }
        }
    }
    return squares;
}

int count_squares(int x, int y, char **map) {
    int width = strlen(map[0]);
    int squares = 0;
    for(int pos_x = x + 1; pos_x < width; pos_x += 1) {
        if(map[y][pos_x] == '#') {
            if(y + (pos_x - x) >= width) continue;
            if(map[y + (pos_x - x)][x] == '#' && map[y + (pos_x - x)][pos_x] == '#') squares += 1;
        }
    }
    return squares;
}

int main() {
    char *num = strtok(data, "\n");
    map = malloc(sizeof(char *) * 1024);
    int i = 0;
    int width = 0;
    int height = 0;
    do {
        width = strlen(num);
        map[i] = calloc(width+1, 1);
        strncpy(map[i], num, width);
        height += 1;
        i += 1;
    } while(num = strtok(NULL, "\n"));

    printf("Size %d, %d\n", width, height);

    int squares = 0;

    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            if(map[y][x] == '#') {
                squares += count_squares(x, y, map);
            }
        }
    }
    printf("Squares: %d\n", squares);
    squares = 0;
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            if(map[y][x] == '#') {
                squares += count_squares_rotate(x, y, map);
            }
        }
    }
    printf("Rotated squares: %d\n", squares);
}
