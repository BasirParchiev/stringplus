#include "s21_string.h"

char *s21_strncat(char *dest, const char *src, size_t n) {
  char *d = dest;
  while (*d) {
    d++;
  }
  size_t i = 0;
  while (i < n && src[i]) {
    d[i] = src[i];
    i++;
  }
  d[i] = '\0';
  return dest;
}
