/*
  Author: Joshua Ajode
  
*/

// Note this parser only supports arithmetic 
// Recursive descent parser

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scanner.h"

typedef struct {
  Scanner scanner;
  Token current;
  int failed;
} Parser;

static double expression(Parser *p);

static void next(Parser *p){
  p->current = scanner_next(&p->scanner);
}
// Report only first error
static void fail(Parser *p, const char* message){
  if(!p->failed)
    printf("error: %s\n", message);
  p->failed = 1;
}

// factor -> NUMBER | (expression) | -
static double factor(Parser *p){
  double value = 0;
  
  if(p->failed){
    return 0;
  }
  if(p->current.type == TOKEN_INT_LIT || p->current.type == TOKEN_FLOAT_LIT){
    value = strtod(p->current.start, NULL);
    next(p);
  }else if(p->current.type == TOKEN_MINUS){
    next(p);
    value =-factor(p);
  }else if(p->current.type == TOKEN_LPARE){
    next(p);
    value = expression(p);
    if(p->current.type == TOKEN_RPARE)
      next(p);
    else
      fail(p, "expected')");
      
  }else{
    fail(p, "Expected a number of '('");
  }
  return value;
}

static double term(Parser *p){
  double value = factor(p);

}