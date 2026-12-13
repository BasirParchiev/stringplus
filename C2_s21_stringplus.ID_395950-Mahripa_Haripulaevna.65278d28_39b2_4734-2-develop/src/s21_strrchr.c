#include "s21_string.h"

char *s21_strrchr(const char *str, int c) {
  char *last = s21_NULL;

  for (; *str != '\0'; str++) {
    if (*str == (char)c) {
      last = (char *)str;
    }
  }

  if (c == '\0') {
    last = (char *)str;
  }

  return last;
}
