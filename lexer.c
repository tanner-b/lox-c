#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "lexer.h"
#include "token.h"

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

bool lexer_match(Lexer *lexer, char expected, const char *source_code) {
    if (lexer->current > lexer->source_code_length) {
        return false;
    }
    if (source_code[lexer->current++] != expected) {
        return false;
    }
    
    return true;
}

void lexer_parse(Lexer *lexer) {
    TokenList token_list;
    token_list.capacity = 1024;
    token_list.items = malloc(sizeof(Token) * token_list.capacity);
    token_list.size = 0;
    const char *source_code = lexer->source_code;

    while (lexer->current < lexer->source_code_length) {
        char c = source_code[lexer->current++];
        switch (c)
        {
        case '(': token_list_append(&token_list, new_token(TK_LEFT_PAREN,   lexer->line, 0, NULL)); break;
        case ')': token_list_append(&token_list, new_token(TK_RIGHT_PAREN,  lexer->line, 0, NULL)); break;
        case '{': token_list_append(&token_list, new_token(TK_LEFT_BRACE,   lexer->line, 0, NULL)); break;
        case '}': token_list_append(&token_list, new_token(TK_RIGHT_BRACE,  lexer->line, 0, NULL)); break;
        case ',': token_list_append(&token_list, new_token(TK_COMMA,        lexer->line, 0, NULL)); break;
        case '.': token_list_append(&token_list, new_token(TK_DOT,          lexer->line, 0, NULL)); break;
        case '-': token_list_append(&token_list, new_token(TK_MINUS,        lexer->line, 0, NULL)); break;
        case '+': token_list_append(&token_list, new_token(TK_PLUS,         lexer->line, 0, NULL)); break;
        case ';': token_list_append(&token_list, new_token(TK_SEMICOLON,    lexer->line, 0, NULL)); break;
        case '*': token_list_append(&token_list, new_token(TK_STAR,         lexer->line, 0, NULL)); break;
        
        // Operators
        Token *t;
        case '!':
            t = lexer_match(lexer, '=', source_code) ? new_token(TK_BANG_EQUAL, lexer->line, 0, NULL) : new_token(TK_BANG, lexer->line, 0, NULL);
            token_list_append(&token_list, t);
            break;
        case '=':
            t = lexer_match(lexer, '=', source_code) ? new_token(TK_EQUAL_EQUAL, lexer->line, 0, NULL) : new_token(TK_EQUAL, lexer->line, 0, NULL);
            token_list_append(&token_list, t);
            break;
        case '<':
            t = lexer_match(lexer, '=', source_code) ? new_token(TK_LESS_EQUAL, lexer->line, 0, NULL) : new_token(TK_LESS, lexer->line, 0, NULL);
            token_list_append(&token_list, t);
            break;
        case '>':
            t = lexer_match(lexer, '=', source_code) ? new_token(TK_GREATER_EQUAL, lexer->line, 0, NULL) : new_token(TK_GREATER, lexer->line, 0, NULL);
            token_list_append(&token_list, t);
            break;
        case '/':
            // Comments
            if (lexer_match(lexer, '/', source_code)) {
                while (!lexer_match(lexer, '\n', source_code) && (lexer->current < lexer->source_code_length)) {
                    // spin to end of line
                }
                lexer->line++;
            } else {
                token_list_append(&token_list, new_token(TK_SLASH, lexer->line, 0, NULL)); break;
            }
            break;

        // Ignore Whitespace
        case ' ':
        case '\t':
        case '\r':
            break;

        // String literal
        case '"':
            lexer->start = lexer->current;
            while (!lexer_match(lexer, '"', source_code) && (lexer->current < lexer->source_code_length)) {
                // spin to end of string (and keep track of multiline strings)
                if (source_code[lexer->current] == '\n') {
                    lexer->line++;
                }
            }
            if (lexer->current >= lexer->source_code_length) {
                char *literal = malloc(sizeof(char) * LEXEME_MAX_LENGTH); 
                strncpy(literal, &source_code[lexer->start], lexer->current - lexer->start);
                printf("Unexpected end of string: \"%s... on line %d\n", literal, lexer->line);
                free(literal);
                exit(EXIT_FAILURE);
            }

            // We consumed the other "
            char *string = calloc(LEXEME_MAX_LENGTH, sizeof(char));
            strncpy(string, &source_code[lexer->start], lexer->current - lexer->start - 1);
            token_list_append(&token_list, new_token(TK_STRING, lexer->line, 0, string));
            break;

        case '\n': 
            lexer->line++; 
            break;

        default:
            if (is_digit(c)) {
                lexer->current--;
                lexer->start = lexer->current; 
                while (is_digit(source_code[lexer->current]) && (lexer->current < lexer->source_code_length)) {
                    lexer->current++;
                }
                
                // If fractional, consume the next integral part
                if (lexer_match(lexer, '.', source_code)) {
                    if (!is_digit(source_code[lexer->current])) {
                        // error, number ends with '.'
                        printf("Number missing fractional part on line %d\n", lexer->line);
                        exit(EXIT_FAILURE);
                    }
                    while (is_digit(source_code[lexer->current]) && (lexer->current < lexer->source_code_length)) {
                        lexer->current++;
                    }
                } else {
                    lexer->current--;
                }

                char *string = calloc(LEXEME_MAX_LENGTH, sizeof(char));
                strncpy(string, &source_code[lexer->start], lexer->current - lexer->start);
                double value = atof(string);
                token_list_append(&token_list, new_token(TK_NUMBER, lexer->line, value, NULL));

            }
            //printf("Unexpected character: '%c' on line %d\n", c, lexer->line);
            //exit(EXIT_FAILURE);
            break;
        }       
    }
    token_list_append(&token_list, new_token(TK_EOF, lexer->line, 0, NULL));

    // DEBUG PRINT TOKENS
    printf("\n");
    printf("[Line] [Token]          | Num      | String\n");
    printf("-------------------------------------------\n");
    for (int i = 0; i<token_list.size; i++) {
        Token *token = token_list.items[i];
        printf("[%4d] %-16s | %08.2f | %s\n", token->line, token_type_to_string(token->type), token->number, token->string);
    }
    printf("-------------------------------------------\n\n");
    printf("%s\n\n", source_code);

    free(token_list.items);
}