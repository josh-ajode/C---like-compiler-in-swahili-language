#include <ctype.h>
#include <string.h>
#include "scanner.h"

void scanner_init(Scanner *s, const char * source, size_t length){
  s->current = source;
  s->end = source + length;
  s->line = 1;
  s->column = 1;
}

static int at_end(const Scanner *s){
  return s->current >= s->end;
}

// Look at ahead n characters without consuming; '\0' past the end
static char peek_at(const Scanner *s, size_t n){
  return (size_t)(s->end - s->current) > n ? s->current[n]:'\0';
}

static char peek(const Scanner *s) {
  return peek_at(s, 0);
}
static char advance(Scanner *s){
  char c = *s->current++;
  if(c == '\n'){
    s->line++;
    s->column = 1;
  }else{
    s->column++;
  }
  return c;
}  

static int match(Scanner *s, char expected){
  if(at_end(s) || peek(s) != expected)
    return 0;
  advance(s);
  return 1;
}

static int is_digit(char c){
  return isdigit((unsigned char)c);
}
static int is_alpha(char c){
  return isalpha((unsigned char)c) || c == '_';
}

static int is_alnum(char c){
  return is_alpha(c) || is_digit(c);
}

static Token make(const Scanner *s, Token t, TokenType type){
  t.type = type;
  t.length = (size_t) (s->current - t.start);
  return t;
}
static Token error(const Scanner *s, Token t, const char * message){
  t = make(s, t, TOKEN_ERROR);
  t.message = message;
  return t;
}
/*  Skip spaces and comments and returns 0 on an unterminated block comment, leaving starting position aat bad*/
static int skip_trivial(Scanner *s, Token *bad){
  for(;;){
    char c = peek(s);
    if(!at_end(s) && isspace((unsigned char)c)){
      advance(s);

    }else if(c == '/' && peek_at(s, 1) == '/'){
      // This is for inline comment just skip this code
      while(!at_end(s) && peek(s) != '\n'){
        advance(s);
      }
    }else if(c == '/' && peek_at(s, 1) == '*'){
      bad->start = s->current;
      bad->line = s->line;
      bad->column = s->column;
      advance(s);
      advance(s);
      while(!at_end(s) && !(peek(s) == '*' && peek_at(s, 1) == '/'))
        advance(s);
      if(at_end(s))
        return 0;
      advance(s);
      advance(s);
    }else{
      return 1;
    }
  }
}
static TokenType keyword_or_identifier(const char *start, size_t length){
  // Keywords in swahili
  static const struct {
    const char *text;
    TokenType type;

  } keywords[] = {
    {"kama", TOKEN_IF}, {"sivyo", TOKEN_ELSE}, {"wakati", TOKEN_WHILE},
    {"kwa", TOKEN_FOR}, {"rudisha", TOKEN_RETURN}, {"namba", TOKEN_INT},
    {"desimali", TOKEN_FLOAT}, {"herufi", TOKEN_CHAR}, {"tupu", TOKEN_VOID},
    {"vunja", TOKEN_BREAK}, {"endelea", TOKEN_CONTINUE}
  };
  size_t i;

  for(i = 0; i < sizeof keywords / sizeof keywords[0]; i++){
    if(strlen(keywords[i].text) == length && memcmp(keywords[i].text, start, length) == 0){
      return keywords[i].type;
    }

  }
  return TOKEN_IDENTIFIER;
}

static Token identifier(Scanner *s, Token t){
  while (is_alnum(peek(s)))
    advance(s);
  return make(s, t, keyword_or_identifier(t.start, (size_t)(s->current - t.start)));
}

static Token number(Scanner *s, Token t){
  TokenType type = TOKEN_INT_LIT;
  while(is_digit(peek(s)))
    advance(s);
  if(peek(s) == '.' && is_digit(peek_at(s, 1))){
    type = TOKEN_FLOAT_LIT;
    advance(s);
    while(is_digit(peek(s)))
      advance(s);
  }
  if(peek(s) == 'e' || peek(s) ==  'E'){
    size_t n = (peek_at(s, 1) == '+' || peek_at(s, 1) == '-') ? 2 : 1;
    if(is_digit(peek_at(s, n))){
      type = TOKEN_FLOAT_LIT;
      while(n--)
        advance(s);
      while(is_digit(peek(s)))
        advance(s);
    }
    
  }
  if(is_alpha(peek(s)) || peek(s) == '.'){
      while(is_alnum(peek(s)) || peek(s) == '.')
        advance(s);
      return error(s, t, "malformed number");
      // eg 333..
    }
    return make(s, t, type);
}

static Token quoted(Scanner *s, Token t, char quote){
  int count = 0;
  int bad_escape = 0;

  while(!at_end(s) && peek(s) != quote && peek(s) != '\n'){
    if(advance(s) == '\\'){
      if(at_end(s) || peek(s) == '\n')
      break;
    if(!peek(s) || !strchr("ntr0\\'\"", advance(s)))
      bad_escape = 1;
    
    }
    count++;
  }
  if(!match(s, quote))
    return error(s, t, quote == '"'? "unterminated string": "unterminated character literal");
  if(bad_escape)
    return error(s, t, "invalid escape sequence");
  if(quote == '\'' && count != 1)
    return error(s, t, "character literal must hold one character");
  return make(s, t, quote == '"' ? TOKEN_STRING_LIT : TOKEN_CHAR_LIT);
}

Token scanner_next(Scanner *s){
  Token t = {TOKEN_EOF, NULL, 0, 0, 0, NULL};
  char c;

  if(!skip_trivial(s, &t))
    return error(s, t, "unterminated comment");
  
  t.start = s->current;
  t.line = s->line;
  t.column = s->column;
  if(at_end(s))
     return make(s, t, TOKEN_EOF);

  c = advance(s);

  if(is_alpha(c))
    return identifier(s, t);
  if(is_digit(c))
    return number(s, t);

  switch (c) {
    case '(': return make(s, t, TOKEN_LPARE);
    case ')': return make(s, t, TOKEN_RPARE);
    case '{': return make(s, t, TOKEN_LBRACE);
    case '}': return make(s, t, TOKEN_RBRACE);
    case '[': return make(s, t, TOKEN_LBRACKET);
    case ']': return make(s, t, TOKEN_RBRACKET);
    case ';': return make(s, t, TOKEN_SEMI);
    case ',': return make(s, t, TOKEN_COMMA);
    case '*': return make(s, t, TOKEN_STAR);
    case '/': return make(s, t, TOKEN_SLASH);
    case '%': return make(s, t, TOKEN_PERCENTAGE);
    case '"':
    case '+':
      if(match(s, '+')) return make(s, t, TOKEN_INCREMENT);
      return make(s, t, match(s, '=') ? TOKEN_PLUS_ASSIGNMENT: TOKEN_PLUS);
    case '-':
      if(match(s, '-')) return make(s, t, TOKEN_DECREMENT);
      return make(s, t, match(s, '=') ? TOKEN_MINUS_ASSIGNMENT: TOKEN_MINUS);
    case '=': return make(s, t, match(s, '=') ? TOKEN_EQUAL: TOKEN_ASSIGN); // if == then TOKEN EQUAL else TOKEN_ASSIGN
    case '!': return make(s, t, match(s, '=') ? TOKEN_NE: TOKEN_NOT); // if != then TOKEN NE else TOKEN_ASSIGN
    case '<': return make(s, t, match(s, '=') ? TOKEN_LE: TOKEN_LT); // if <= then TOKEN_LE else TOKEN_LT
    case '>': return make(s, t, match(s, '=') ? TOKEN_GE: TOKEN_GT); // if >= then TOKEN GE else TOKEN_GT

    case '&':
      if(match(s, '&')) return make(s, t, TOKEN_AND); // // if && then TOKEN AND
      break;
    case '|':
      if(match(s, '|')) return make(s, t, TOKEN_OR);
      break;
   
    case '\'':
      return quoted(s, t, c);
    
  }
  return error(s, t, "unexpected character");

}
const char *token_name(TokenType type){
  static const char * const names[]  = {
    "IDENTIFIER", "INT_LIT", "FLOAT_LIT", "CHAR_LIT", "STRING_LIT", "IF", "ELSE", "WHILE", "FOR", "RETURN", "INT", "FLOAT", "CHAR", "VOID", "BREAK", "CONTINUE",
    "PLUS", "MINUS", "STAR", "SLASH", "PERCENTAGE", "AND",
    "OR","INCREMENT","DECREMENT", "ASSIGN", "EQUAL", "NOT", "NE", "LT", "LE", "GT", "GE", "PLUS_ASSIGNMENT", "MINUS_ASSIGNMENT", "LPARE", "RPARE", "LBRACE", "RBRACE", "LBRACKET", "RBRACKET", "SEMI", "COMMA", "ERROR", "EOF"  };
    return names[type];
}