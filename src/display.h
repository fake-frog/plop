#ifndef DISPLAY_H
#define DISPLAY_H

#include "lex.h"
#include "errors.h"

void print_token(Token t, char *buf);
void print_errors(ErrorList error_list);

#endif
