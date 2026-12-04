#include <stdio.h>
#include <stdlib.h>
#include "scanner.h"
static char *read_all(FILE *f, size_t * length);
int main(int argc, char **argv){
  FILE *f = stdin;
  char *source;
  size_t length;
  Scanner s;
  Token t;
  int count = 0; 
  int error = 0;

  if(argc > 2){
    fprintf(stderr, "usage: %s [file]\n", argv[0]);
    return 2;
  }
  if(argc == 2 && !(f = fopen(argv[1], "rb"))){
    perror(argv[1]);
    return 2;
  }

  source = read_all(f, &length);
  if(f != stdin)
    fclose(f);
  if(!source){
    fprintf(stderr, "error: could not read input \n");
    return 2;
  }

  scanner_init(&s, source, length);
  printf("%-5s %-4s %-13s %s\n", "LINE", "COL", "TOKEN", "LEXEME");
  while((t = scanner_next(&s)).type != TOKEN_EOF){
    if(t.type == TOKEN_ERROR){
      error++;
    
      printf("%d:%d: error: %s: %.*s\n", t.line, t.column, t.message, (int)(t.length > 40 ? 40 : t.length), t.start);
    }else{
      count++;
      printf("%-5d %-4d %-13s %.*s\n",t.line, t.column, token_name(t.type), (int)t.length, t.start);

    }
  }
  printf("\n%d tokens, %d errors\n", count, error);
  free(source);
  return error ? 1: 0;



}

static char *read_all(FILE *f, size_t *length){
  size_t cap = 4096, len = 0, n;
  char *buf = malloc(cap);
  while(buf && (n = fread(buf + len, 1, cap - len, f)) > 0){
    len += n;
    if(len == cap){
      char *bigger = realloc(buf, cap *= 2);
      if(!bigger)
        free(buf);
      buf = bigger;
    }
  }
  if(buf && ferror(f)){
    free(buf);
    buf = NULL;
  }
  *length = len;
  return buf;

}