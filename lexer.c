#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "lexer.h"
#include "token.h"

bool lexer_match_char(Lexer *lexer, char c) {
    return (lexer->current <= lexer->source_code_length) && 
        lexer->source_code[lexer->current] == c;
}

bool lexer_match_string(Lexer *lexer, char* s, int length) {
    for (int i = 0; i < length; i++) {
        if (lexer->current + i >= lexer->source_code_length) {
            return false;
        }

        if (lexer->source_code[lexer->current + i] != s[i]) {
            return false;
        }
    }
    return true;
}

void lexer_advance(Lexer *lexer) {
    lexer->current++;
}

bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

bool is_alpha(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           c == '_';
}

void lexer_init(Lexer *lexer, const char *source_code) {
    lexer->start = 0;
    lexer->current = 0;
    lexer->line = 1;
    lexer->source_code = source_code;
    lexer->source_code_length = strlen(source_code);
}

void lexer_parse(Lexer *lexer) {
    TokenList *token_list = malloc(sizeof(Token));
    token_list->capacity = 1024;
    token_list->items = malloc(sizeof(Token) * token_list->capacity);
    token_list->size = 0;
    const char *source_code = lexer->source_code;

    while (lexer->current < lexer->source_code_length) {
        char c = source_code[lexer->current];
        lexer_advance(lexer);
        switch (c) {
            case '(': { token_list_append(token_list, new_token(TK_LEFT_PAREN,   lexer->line, 0, NULL)); } break;
            case ')': { token_list_append(token_list, new_token(TK_RIGHT_PAREN,  lexer->line, 0, NULL)); } break;
            case '{': { token_list_append(token_list, new_token(TK_LEFT_BRACE,   lexer->line, 0, NULL)); } break;
            case '}': { token_list_append(token_list, new_token(TK_RIGHT_BRACE,  lexer->line, 0, NULL)); } break;
            case ',': { token_list_append(token_list, new_token(TK_COMMA,        lexer->line, 0, NULL)); } break;
            case '.': { token_list_append(token_list, new_token(TK_DOT,          lexer->line, 0, NULL)); } break;
            case '-': { token_list_append(token_list, new_token(TK_MINUS,        lexer->line, 0, NULL)); } break;
            case '+': { token_list_append(token_list, new_token(TK_PLUS,         lexer->line, 0, NULL)); } break;
            case ';': { token_list_append(token_list, new_token(TK_SEMICOLON,    lexer->line, 0, NULL)); } break;
            case '*': { token_list_append(token_list, new_token(TK_STAR,         lexer->line, 0, NULL)); } break;
            
            // Operators
            Token *t;
            case '!': {
                t = lexer_match_char(lexer, '=') ? new_token(TK_BANG_EQUAL, lexer->line, 0, NULL) : new_token(TK_BANG, lexer->line, 0, NULL);
                token_list_append(token_list, t);
                lexer_advance(lexer);  
            } break;

            case '=': {
                t = lexer_match_char(lexer, '=') ? new_token(TK_EQUAL_EQUAL, lexer->line, 0, NULL) : new_token(TK_EQUAL, lexer->line, 0, NULL);
                token_list_append(token_list, t);
                lexer_advance(lexer);
            } break;

            case '<': {
                t = lexer_match_char(lexer, '=') ? new_token(TK_LESS_EQUAL, lexer->line, 0, NULL) : new_token(TK_LESS, lexer->line, 0, NULL);
                token_list_append(token_list, t);
                lexer_advance(lexer);    
            } break;

            case '>': {
                t = lexer_match_char(lexer, '=') ? new_token(TK_GREATER_EQUAL, lexer->line, 0, NULL) : new_token(TK_GREATER, lexer->line, 0, NULL);
                token_list_append(token_list, t);
                lexer_advance(lexer); 
            } break;

            case '/': {
                // Comments
                if (lexer_match_char(lexer, '/')) {
                    lexer_advance(lexer);
                    while (!lexer_match_char(lexer, '\n') && (lexer->current < lexer->source_code_length)) {
                        lexer_advance(lexer);
                    }
                    lexer_advance(lexer);
                    lexer->line++;
                } else {
                    token_list_append(token_list, new_token(TK_SLASH, lexer->line, 0, NULL)); break;
                }
            } break;

            // Ignore Whitespace
            case ' ':
            case '\t':
            case '\r': 
                break;

            // String literal
            case '"': {
                lexer->start = lexer->current;
                while (!lexer_match_char(lexer, '"') && (lexer->current < lexer->source_code_length)) {
                    // spin to end of string (and keep track of multiline strings)
                    lexer_advance(lexer);
                    if (lexer_match_char(lexer, '\n')) {
                        lexer->line++;
                    }
                }

                if (lexer->current >= lexer->source_code_length) {
                    char *literal = malloc(sizeof(char) * LEXEME_MAX_LENGTH); 
                    int length = lexer->current - lexer->start;
                    strncpy(literal, &source_code[lexer->start], length);
                    literal[length] = '\0';
                    printf("String never terminated: \"%s... on line %d\n\"", literal, lexer->line);
                    free(literal);
                    exit(EXIT_FAILURE);
                }

                // We consumed the other "
                char *string = calloc(LEXEME_MAX_LENGTH, sizeof(char));
                strncpy(string, &source_code[lexer->start], lexer->current - lexer->start);
                token_list_append(token_list, new_token(TK_STRING, lexer->line, 0, string));
                lexer_advance(lexer);
            } break;

            case '\n': {
                lexer->line++;
            } break;

            default: {
                if (is_digit(c)) {
                    // NUMBER
                    lexer->current--;
                    lexer->start = lexer->current; 
                    while (is_digit(source_code[lexer->current]) && (lexer->current < lexer->source_code_length)) {
                        lexer_advance(lexer);
                    }
                    
                    // If fractional, consume the next integral part
                    if (lexer_match_char(lexer, '.')) {
                        lexer_advance(lexer);
                        if (!is_digit(source_code[lexer->current])) {
                            // error, number ends with '.'
                            printf("Number missing fractional part on line %d\n", lexer->line);
                            exit(EXIT_FAILURE);
                        }
                        while (is_digit(source_code[lexer->current]) && (lexer->current < lexer->source_code_length)) {
                            lexer_advance(lexer);
                        }
                    }

                    char *string = calloc(LEXEME_MAX_LENGTH, sizeof(char));
                    strncpy(string, &source_code[lexer->start], lexer->current - lexer->start);
                    double value = atof(string);
                    token_list_append(token_list, new_token(TK_NUMBER, lexer->line, value, NULL));
                } else if (is_alpha(c)) {
                    //IDENTIFIER

                } else {
                    //printf("Unexpected character: '%c' on line %d\n", c, lexer->line);
                    //exit(EXIT_FAILURE);
                }
            }
        }       
    }
    token_list_append(token_list, new_token(TK_EOF, lexer->line, 0, NULL));

    // DEBUG PRINT TOKENS
    printf("\n");
    printf("[Line] [Token]          | Num      | String\n");
    printf("-------------------------------------------\n");
    for (int i = 0; i<token_list->size; i++) {
        Token *token = token_list->items[i];
        printf("[%4d] %-16s | %08.2f | %s\n", token->line, token_type_to_string(token->type), token->number, token->string);
    }
    printf("-------------------------------------------\n\n");
    printf("%s\n\n", source_code);

    free(token_list->items);
    free(token_list);
}