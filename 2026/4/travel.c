#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/param.h>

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
    UNKNOWN,
} color;

color c2color(char c) {
    if(c == 'r') return RED;
    if(c == 'o') return ORANGE;
    if(c == 'y') return YELLOW;
    if(c == 'g') return GREEN;
    if(c == 'b') return BLUE;
    if(c == 'v') return VIOLET;
    if(c == '?') return UNKNOWN;
}

char color2c(color c) {
    if(c == RED) return 'r';
    if(c == ORANGE) return 'o';
    if(c == YELLOW) return 'y';
    if(c == GREEN) return 'g';
    if(c == BLUE) return 'b';
    if(c == VIOLET) return 'v';
    if(c == UNKNOWN) return '?';
}
void make_candidates(char *line, color *candidates) {
    for(int i = 0; line[i] != '\0'; i++) {
        if(line[i] == '?') continue;
        color clr = c2color(line[i]);
        for(int j = 0; j < 6; j++) {
            if(candidates[j] == UNKNOWN) {
                candidates[j] = clr;
                break;
            }
            if(candidates[j] == clr) break;
        }
    }
}

void print_candidates(color *candidates) {
    for(int i = 0; i < 6; i++) {
        if(candidates[i] == UNKNOWN) {
            printf("\n");
            return;
        }
        printf("%d ", candidates[i]);
    }
}

int num_candidates(color *candidates) {
    int sum = 0;
    for(int i = 0; i < 6; i++){
        if(candidates[i] == UNKNOWN) return sum;
        sum += 1;
    }
}

color select_candidate(color *candidates, int num, int seed) {
    return candidates[seed % num];
}

int check_combination(char *line, color *candidates, int min_len, int len, int combination, char *temp_line) {
    memset(temp_line, 0, 100);
    for(int i = 0; i < len; i++) {
        temp_line[i] = color2c(select_candidate(candidates, min_len, combination / (pow(min_len, i))));
    }

    for(int i = 0; i < strlen(line); i++) {
        if(line[i] == '?') continue;
        if(line[i] == temp_line[i % len]) continue;
        return 0;
    }
    printf("solution: %s - %d\n", temp_line, strlen(temp_line));
    return 1;
}

int num_instructions(char *line, char *temp, color *candidates) {
    for(int i = 0; i < 6; i++) candidates[i] = UNKNOWN;
    int instructions = 0;
    printf("%s - ", line);
    make_candidates(line, candidates);
    int min_len = num_candidates(candidates);
    if(min_len < 2) {
        printf("solution: ? - 1\n");
        return 1;
    }
    int found = 0;
    for(int len = min_len; len < strlen(line); len++) {
        int combinations = pow(min_len, len);
        for(int i = 0; i < combinations; i++) {
            if(check_combination(line, candidates, min_len, len, i, temp)) {
                found = 1;
                break;
            } 
        }
        if(found) {
            return len;
        }
    }
    printf("solution: %s - %d\n", line, strlen(line));
    return strlen(line);
}

int main() {
    color candidates[] = {UNKNOWN, UNKNOWN, UNKNOWN, UNKNOWN, UNKNOWN, UNKNOWN};
    char *line = strtok(data, "\n");
    char temp_line[100];
    int instructions = 0;
    do {
        instructions += num_instructions(line, temp_line, candidates);
        printf("%d\n", instructions);
    } while(line = strtok(NULL, "\n"));

    printf("Total instructions: %d\n", instructions);

}
