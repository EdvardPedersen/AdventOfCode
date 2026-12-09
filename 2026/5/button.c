#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/param.h>

char data[] = {
#embed "input"
};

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

typedef enum {
    OCTAL = 1,
    BACKSPACE,
    DIV,
    MUL,
    SET,
    SWAP,
} op_e;

typedef struct {
    int num;
    int tnum;
    op_e operation;
} op;

op get_op(char *data) {
    op ret;
    ret.operation = 0;
    ret.num = 0;
    ret.tnum = 0;
    if(strcmp(data, "[oct]") == 0) {
        ret.operation = OCTAL;
        return ret;
    }
    if(strcmp(data, "[bksp]") == 0) {
        ret.operation = BACKSPACE;
        return ret;
    }
    if(sscanf(data, "[/%d]", &ret.num)) {
        ret.operation = DIV;
    }
    if(sscanf(data, "[*%d]", &ret.num)) {
        ret.operation = MUL;
    }
    if(sscanf(data, "[%d->%d]", &ret.num, &ret.tnum)) {
        ret.operation = SWAP;
    }
    if(sscanf(data, "[%d]", &ret.num)) {
        ret.operation = SET;
    }
    return ret;
}

int main() {
    char *operation = strtok(data, " ");
    int numbers[1000] = {0};
    do {
        op opr = get_op(operation);
        printf("%d\n", opr.operation );
    } while(operation = strtok(NULL, " "));

}
