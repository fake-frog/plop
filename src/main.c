#include <stddef.h>
#include <stdio.h>
#include "errors.h"
#include "lex.h"
#include "display.h"

int main(int argc, char *argv[]) {
  printf("\n---------- BEGIN PROGRAM ----------\n\n");

  char *file_path;

  if (argc > 1) {
    file_path = argv[1];
  } else {
    printf("NO FILE PATH GIVEN\n");
    return 1;
  }

  FileBuffer file_buffer = read_file(file_path);
  if (!file_buffer.buf) {
    printf("No file by that name\n");
    return 1;
  }

  FileTokens ft = get_tokens(file_buffer);
  //parse_tokens(&ft);

  printf("Token Length: %d\n", (int)ft.token_count);

  for (size_t i = 0; i < ft.token_count; i++) {
    print_token(ft.tokens[i], ft.file_buf.buf);
  }

  print_errors(ERROR_LIST);

  printf("\n----------- END PROGRAM -----------\n\n");
}
