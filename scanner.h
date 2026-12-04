#ifndef SCANNER_H
#define SCANNER_H

#include <stddef.h>

typedef enum{
  // Literals and names
  TOKEN_IDENTIFIER, TOKEN_INT_LIT, TOKEN_FLOAT_LIT, TOKEN_CHAR_LIT, TOKEN_STRING_LIT,
  //Keywords
  TOKEN_IF, TOKEN_ELSE,TOKEN_WHILE, TOKEN_FOR, TOKEN_RETURN, TOKEN_INT, TOKEN_FLOAT, TOKEN_CHAR, TOKEN_VOID, TOKEN_BREAK, TOKEN_CONTINUE,

  // Operators
  TOKEN_PLUS, TOKEN_MINUS, TOKEN_STAR, TOKEN_SLASH, TOKEN_PERCENTAGE, TOKEN_AND, TOKEN_OR, TOKEN_INCREMENT, TOKEN_DECREMENT, TOKEN_ASSIGN, TOKEN_EQUAL, TOKEN_NOT, TOKEN_NE, TOKEN_LT, TOKEN_LE, TOKEN_GT, TOKEN_GE, TOKEN_PLUS_ASSIGNMENT,
  TOKEN_MINUS_ASSIGNMENT,
  
  //Punctuation
  TOKEN_LPARE, TOKEN_RPARE, TOKEN_LBRACE, TOKEN_RBRACE, TOKEN_LBRACKET, TOKEN_RBRACKET, TOKEN_SEMI, TOKEN_COMMA,

  //Special
  TOKEN_ERROR, TOKEN_EOF
} TokenType;

typedef struct{
  TokenType type;
  const char *start;
  size_t length;
  int line;
  int column;
  const char *message; //This will be only for TOKEN_ERROR
} Token;

typedef struct{
  const char * current;
  const char * end;
  int line;
  int column;
} Scanner;
void scanner_init(Scanner *s, const char *source, size_t length);
Token scanner_next(Scanner *s);
const char *token_name(TokenType type);

#endif