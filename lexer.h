#pragma once

typedef struct {
    int start;
    int current;
    int line;
    const char *source_code;
    int source_code_length;
} Lexer;

void lexer_parse(Lexer *lexer);
void lexer_init(Lexer *lexer, const char *source_code); 