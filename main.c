#include <stdio.h>
#include <stdlib.h>
#include <sysexits.h>
#include <stdint.h>
#include <errno.h>
#include <stdbool.h>
#include <string.h>

#include "token.h"
#include "lexer.h"


void run(const char *source_code) {
    Lexer lexer;
    lexer_init(&lexer, source_code);
    lexer_parse(&lexer);
}

void run_file(FILE *input) {
    // Read into one large buffer, we assume ASCII
    size_t capacity = 1024;
    size_t index = 0;
    char *buffer = malloc(capacity);
    int ch;

    while ((ch = fgetc(input)) != EOF) {
        if (index + 1 >= capacity) {
            capacity *= 2;
            buffer = realloc(buffer, capacity);
        }

        buffer[index] = (char)ch;
        index++;
    }
    buffer[index] = '\0';
    
    run(buffer);
    free(buffer);
}

void run_interactive() {
    char input[256];
    while(1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        run(input);
    }
} 

int main(int argc, char *argv[]) {
    printf("Number of arguments: %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("Argument %d: %s\n", i, argv[i]);
    }
    
    if (argc == 1) {
        run_interactive();
        return 0;
    } 

    FILE *input;
    input = fopen(argv[1], "r");
    if (!input) {
        perror("Error opening file");
        return 1;
    }
    run_file(input);
    fclose(input);
    
    return 0;
}