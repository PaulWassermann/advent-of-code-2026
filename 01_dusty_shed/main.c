#include <stdio.h>
#include <stdlib.h>

#define DYNARR_INIT_CAP 128
#define DYNARR_SUCCESS 0
#define DYNARR_INIT_ERROR 1
#define DYNARR_PUSH_ERROR 2
#define DYNARR_PEEK_ERROR 3

typedef struct counter_ {
    int value;
    size_t count;
} counter;

typedef struct dynarr_ {
    counter *values;
    size_t len;
    size_t cap;
} dynarr;

int dynarr_init(dynarr *arr) {
    arr->values = malloc(DYNARR_INIT_CAP * sizeof(*arr->values));

    if (arr->values == NULL) {
        printf("Couldn't allocate memory for dynamic array values\n");
        return DYNARR_INIT_ERROR;
    }

    arr->len = 0;
    arr->cap = DYNARR_INIT_CAP;

    return DYNARR_SUCCESS;
}

int dynarr_push(dynarr *arr, counter value) {
    if (arr->len == arr->cap) {
        arr->cap *= 2;
        void *tmp = realloc(arr->values, arr->cap * sizeof(*arr->values));
        
        if (tmp == NULL) {
            printf("Couldn't reallocate memory for dynamic array values\n");
            return DYNARR_PUSH_ERROR;
        }

        arr->values = tmp;
    }

    arr->values[arr->len++] = value;
    
    return DYNARR_SUCCESS;
};

int dynarr_peek(dynarr *arr, size_t idx, counter **out) {
    if (idx >= arr->len) {
        printf("Tried accessing index past array length (idx=%zu, len=%zu)\n", idx, arr->len);
        return DYNARR_PEEK_ERROR;
    }

    *out = &arr->values[idx];

    return DYNARR_SUCCESS;
}

int main(int argc, char *argv[]) {
    dynarr arr; 
    int num;
    counter *c;

    dynarr_init(&arr);

	FILE *input = fopen("input.txt", "r");

    if (input == NULL) {
        printf("Couldn't open input file\n");
        exit(EXIT_FAILURE);
    }

	while (fscanf(input, "%d", &num) == 1) {
        size_t i = 0;
        for (; i < arr.len; i++) {
            dynarr_peek(&arr, i, &c);

            if (c->value == num) {
                c->count++; 
                break;
            }
        }

        if (i == arr.len) {
            dynarr_push(&arr, (counter) { .value = num, .count = 1 });
        }
	}

    counter c1 = {0}, c2 = {0}, c3 = {0};
    
    for (size_t i = 0; i < arr.len; i++) {
        dynarr_peek(&arr, i, &c);

        if (c->count > c1.count) {
            c3 = c2;
            c2 = c1;
            c1 = *c;
        } 
        else if (c->count > c2.count) {
            c3 = c2;
            c2 = *c;
        }
        else if (c->count > c3.count) {
            c3 = *c;
        }
    }

    printf("Three most frequent elements:\n");
    printf("%d (count: %zu)\n", c1.value, c1.count);
    printf("%d (count: %zu)\n", c2.value, c2.count);
    printf("%d (count: %zu)\n", c3.value, c3.count);

    for (size_t i = 0; i < arr.len; i++) {
        dynarr_peek(&arr, i, &c);

        if (c->count < c1.count) {
            c3 = c2;
            c2 = c1;
            c1 = *c;
        } 
        else if (c->count < c2.count) {
            c3 = c2;
            c2 = *c;
        }
        else if (c->count < c3.count) {
            c3 = *c;
        }
 
    }

    printf("Three least frequent elements:\n");
    printf("%d (count: %zu)\n", c1.value, c1.count);
    printf("%d (count: %zu)\n", c2.value, c2.count);
    printf("%d (count: %zu)\n", c3.value, c3.count);

    fclose(input);

	return EXIT_SUCCESS;
}
