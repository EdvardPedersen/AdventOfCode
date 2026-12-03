#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 1000

char data[] = {
#embed "input"
};

char **map;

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
}
