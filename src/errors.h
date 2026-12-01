#ifndef ERRORS_H
#define ERRORS_H
#include "base.h"
#include "lex.h"

typedef struct {
  u32 line_num;
  u32 char_num;
  const char *file_name;
} FileLoc;

typedef enum {
  NONE,
  SYNTAX,
  TO_MANY,
} ErrorType;

typedef struct {
  FileLoc loc;
  ErrorType type;
  // TODO: add message string
} Error;

typedef struct {
  Error errors[255];
  u8 loc;
} ErrorList;

extern ErrorList ERROR_LIST;

void append_error(Error err);

FileLoc locate_error(u32 offset, FileBuffer fb);
void print_located_error(char *msg, FileLoc eloc, const char *file_name,
                         const char *str, const int str_len);
#endif
