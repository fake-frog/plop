#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include "base.h"
#include "errors.h"

ErrorList ERROR_LIST = {0};

FileLoc locate_error(u32 offset, FileBuffer fb) {
  char *cp = fb.buf;
  u32 line_count = 1;
  u32 char_count = 0;

  for(size_t i = 0; i < offset; i++) {
    if (*cp == '\n') {
      line_count++;
      char_count = 0;
    }
    char_count++;
    cp++;
  }

  return (FileLoc){line_count, char_count, fb.name};
}


void print_located_error(char *msg, FileLoc eloc, const char *file_name, const char *str, const int str_len) {
  // FIXME: apparently passing escape sequnces into stderr is bad?
  const char *clean_str;
  int clean_len = 0;

  if (*str == '\n') {
    clean_str = "EOL";
    clean_len = 3;
  } else {
    clean_str = str;
    clean_len = str_len;
  }

  fprintf(stderr,
          "\x1b[31m---------\n| ERROR | \x1b[0m%s [%d:%d] '%.*s' -> %s "
          "\x1b[31m\n---------\x1b[0m\n",
          file_name, eloc.line_num, eloc.char_num, clean_len, clean_str, msg);
}

void append_error(Error err) {
  if (ERROR_LIST.loc < 254) {
    ERROR_LIST.errors[(ERROR_LIST.loc)++] = err;
  } else {
    ERROR_LIST.errors[ERROR_LIST.loc] = (Error){{0}, TO_MANY};
  }
}
