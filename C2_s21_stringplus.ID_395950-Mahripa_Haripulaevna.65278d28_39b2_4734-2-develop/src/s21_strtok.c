#include "s21_string.h"

char *s21_strtok(char *str, const char *delim) {
  static char *static_str = 0;
  if (str) static_str = str;
  if (!static_str) return NULL;

  char *s = static_str;
  while (*s && s21_strchr(delim, *s)) {
    s++;
  }
  if (!*s) {
    static_str = s;
    return NULL;
  }
  char *token = s;
  while (*s && !s21_strchr(delim, *s)) {
    s++;
  }
  if (*s) {
    *s = '\0';
    static_str = s + 1;
  } else {
    static_str = s;
  }
  return token;
}
