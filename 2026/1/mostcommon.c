#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 1000

char data[] = {
#embed "input"
};

typedef struct {
    int num;
    int occurences;
} entry_t;

int cmp_entries(const void *a, const void *b) {
    entry_t *ae = (entry_t *)a;
    entry_t *be = (entry_t *)b;
    if(ae->occurences < be->occurences) return 1;
    if(ae->occurences > be->occurences) return -1;
    return 0;
}

int main() {
    entry_t numbers[MAX_NUM] = {0};
    
    char *num = strtok(data, "\n");
    do {
        numbers[atoi(num)].num = atoi(num);
        numbers[atoi(num)].occurences += 1;
    } while(num = strtok(NULL, "\n")) ;


    qsort(&numbers, MAX_NUM, sizeof(entry_t), &cmp_entries);
    long long unsigned mul = numbers[0].num * numbers[1].num * numbers[2].num;
    printf("%llu\n", mul);

    int sum = 1;
    int total = 0;
    for(int i = MAX_NUM - 1; i > 0; i--) {
        if(numbers[i].occurences > 0) {
            sum *= numbers[i].num;
            total += 1;
            if(total == 3) break;
        }
    }
    printf("%llu\n", sum);
}
