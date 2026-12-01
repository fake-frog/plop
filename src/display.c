#include <stdio.h>
#include "errors.h"
#include "lex.h"

static const char *KIND_LUT[] = {
    [NYD] = "NYD", [SEP] = "SEP", [OPT] = "OPT", [LIT] = "LIT",
    [SYM] = "SYM", [KEY] = "KEY", [END] = "END", [SPC] = "SPC",
    [NLN] = "NLN"};

static const size_t kind_lut_len = sizeof(KIND_LUT) / sizeof(KIND_LUT[0]);

static const char *TYPE_LUT[] = {
    [NIL] = "NIL",
    [ADD] = "ADD",
    [MINUS] = "MINUS",
    [DIV] = "DIV",
    [NUM] = "NUM",
    [STR] = "STR",
    [CHR] = "CHR",
    [PROC] = "PROC"
};

static const size_t type_lut_len = sizeof(TYPE_LUT) / sizeof(TYPE_LUT[0]);


void print_token(Token t, char *buf) {
  const char *kind_string = "UNKNOWN KIND";
  const char *type_string = "UNKNOWN TYPE";

  if (t.kind > 0 || t.kind < kind_lut_len) kind_string = KIND_LUT[t.kind];
  if (t.value.tag > 0 || t.value.tag < type_lut_len) type_string = TYPE_LUT[t.value.tag];

  if (*(buf + t.offset) == '\n') {
    printf("NEWLINE ");
  } else if (*(buf + t.offset) == ' '){
    printf("SPACE ");
  } else {
    printf("%.*s ", t.len, buf + t.offset);
  }

  printf("- KIND: %s ", kind_string);

  switch (t.value.tag) {
  case NUM:
    printf("- TYPE: %s ", type_string);
    printf("- VALUE: %f \n", t.value.val.num_v);
    break;
  case STR:
    printf("- TYPE: %s ", type_string);
    printf("- VALUE: %.*s \n", t.len, buf + t.offset);
    break;
  default:
    printf("- TYPE: %s\n", type_string);
  }
}

void print_errors(ErrorList error_list) {
  printf("ERROR COUNT: %d", error_list.loc);

  for (int i = 0; i < error_list.loc; ++i) {
    print_located_error("Error Message", error_list.errors[i].loc,
        error_list.errors[i].loc.file_name, "something", 9);
  }

}
