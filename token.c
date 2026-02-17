#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "token.h"

const char* token_type_to_string(enum TokenType type) {
    switch (type)
    {
    // Single character tokens
    case TK_LEFT_PAREN:    return "TK_LEFT_PAREN";
	case TK_RIGHT_PAREN:   return "TK_RIGHT_PAREN";
	case TK_LEFT_BRACE:    return "TK_LEFT_BRACE";
	case TK_RIGHT_BRACE:   return "TK_RIGHT_BRACE";
	case TK_COMMA:         return "TK_COMMA";
	case TK_DOT:           return "TK_DOT";
	case TK_MINUS:         return "TK_MINUS";
	case TK_PLUS:          return "TK_PLUS";
	case TK_SEMICOLON:     return "TK_SEMICOLON";
	case TK_SLASH:         return "TK_SLASH";
	case TK_STAR:          return "TK_STAR";

    // One or two character tokens
    case TK_BANG:          return "TK_BANG";
	case TK_BANG_EQUAL:    return "TK_BANG_EQUAL";
	case TK_EQUAL:         return "TK_EQUAL";
	case TK_EQUAL_EQUAL:   return "TK_EQUAL_EQUAL";
	case TK_GREATER:       return "TK_GREATER";
	case TK_GREATER_EQUAL: return "TK_GREATER_EQUAL";
	case TK_LESS:          return "TK_LESS";
	case TK_LESS_EQUAL:    return "TK_LESS_EQUAL";

    // Literals
    case TK_IDENTIFIER:    return "TK_IDENTIFIER";
	case TK_STRING:        return "TK_STRING";
	case TK_NUMBER:        return "TK_NUMBER";

    // Keywords
    case TK_AND:           return "TK_AND";
	case TK_CLASS:         return "TK_CLASS";
	case TK_ELSE:          return "TK_ELSE";
	case TK_FALSE:         return "TK_FALSE";
	case TK_FUN:           return "TK_FUN";
	case TK_FOR:           return "TK_FOR";
	case TK_IF:            return "TK_IF";
	case TK_NIL:           return "TK_NIL";
	case TK_OR:            return "TK_OR";
	case TK_PRINT:         return "TK_PRINT";
	case TK_RETURN:        return "TK_RETURN";
	case TK_SUPER:         return "TK_SUPER";
	case TK_THIS:          return "TK_THIS";
	case TK_TRUE:          return "TK_TRUE";
	case TK_VAR:           return "TK_VAR";
	case TK_WHILE:         return "TK_WHILE";
	case TK_EOF:           return "TK_EOF";

    default:            return "TK_UNKOWN";
    }
}

Token* new_token(enum TokenType type, int line, double number, char *string) {
    Token *token = calloc(1, sizeof(Token));
    switch (type)
    {
    case TK_STRING:
        *token = (Token){type, line, .number=0, .string=string};
        return token;
        break;

    case TK_NUMBER:
        *token = (Token){type, line, .number=number, .string=""};
        return token;
        break;
    
    default:
        *token = (Token){type, line, .number=0, .string=""}; 
        return token;
        break;
    }
}

const char* token_to_string(Token *token) {
    char *string = malloc(sizeof(char) * 256);
    sprintf(string, "%s %s %s", token_type_to_string(token->type), "token.lexeme", "token.literal");
    return string;
}

void token_list_append(TokenList *list, Token *token) {
    list->items[list->size] = token;
    list->size++;

    if (list->size + 1 > list->capacity) {
        Token *temp_mem = malloc(sizeof(Token*)*list->capacity*2);
        printf("[DEBUG] Realloc list to capacity: %d\n", list->capacity*2);
        memcpy(temp_mem, list->items, sizeof(Token*)*list->capacity);
        free(list->items);
        list->items = &temp_mem;
        list->capacity *= 2;
    }
}
