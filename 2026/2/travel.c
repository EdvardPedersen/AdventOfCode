#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 1000

char data[] = {
#embed "input"
};

typedef enum {
    RED = 0,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET,
} color;

int distance(color a, color b) {
    if(a >= b) return 6 - (a - b);
    return b - a;
}

color c2color(char c) {
    if(c == 'r') return RED;
    if(c == 'o') return ORANGE;
    if(c == 'y') return YELLOW;
    if(c == 'g') return GREEN;
    if(c == 'b') return BLUE;
    if(c == 'v') return VIOLET;
}

int main() {
    int distances [6][6];
    for(int x = 0; x < 6; x++) {
        for(int y = 0; y < 6; y++) {
           distances[x][y] = distance(x, y);
        }
    }

    int s_dist = 0;
    color last = RED;
    for(int i = 0; i < sizeof(data); i++) {
        color new = c2color(data[i]);
        s_dist += distance(last, new);
        last = new;
    }
    printf("%d\n", s_dist);

    last = RED;
    s_dist = 0;
    color cs[] = {RED, VIOLET, BLUE, GREEN, YELLOW, ORANGE};
    for(int i = 0; i < 6; i++) {
        for(int x = 0; x < sizeof(data); x++) {
            if(c2color(data[x]) == cs[i]) {
                printf("%c", data[x]);
                s_dist += distance(last, cs[i]);
                last = cs[i];
            }
        }
    }
    printf("Rearranged: %d\n", s_dist);
}
