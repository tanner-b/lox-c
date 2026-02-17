#pragma once

#define LEXEME_MAX_LENGTH 64

enum TokenType {
    // Single character tokens
    TK_LEFT_PAREN, TK_RIGHT_PAREN, TK_LEFT_BRACE, TK_RIGHT_BRACE,
    TK_COMMA, TK_DOT, TK_MINUS, TK_PLUS, TK_SEMICOLON, TK_SLASH, TK_STAR, 

    // One or two character tokens
    TK_BANG, TK_BANG_EQUAL, TK_EQUAL, TK_EQUAL_EQUAL,
    TK_GREATER, TK_GREATER_EQUAL, TK_LESS, TK_LESS_EQUAL,

    // Literals
    TK_IDENTIFIER, TK_STRING, TK_NUMBER,

    // Keywords
    TK_AND, TK_CLASS, TK_ELSE, TK_FALSE, TK_FUN, TK_FOR, TK_IF, TK_NIL, TK_OR,
    TK_PRINT, TK_RETURN, TK_SUPER, TK_THIS, TK_TRUE, TK_VAR, TK_WHILE,

    TK_EOF
};

typedef struct Token {
    enum TokenType type;
    int line;
    union {
        double  number;
        char    *string;
        char    *lexeme;
    } data;
    /*
    char lexeme[LEXEME_MAX_LENGTH];
    char literal[LEXEME_MAX_LENGTH];
    char debug_string[256];
    */
} Token;

typedef struct TokenList {
    Token *items;
    int capacity;
    int size;
} TokenList;

Token new_token(enum TokenType type, int line, double number, char *string);
const char* token_type_to_string(enum TokenType type);
const char* token_to_string(Token token);
void token_list_append(TokenList *list, Token token);