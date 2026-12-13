#include "s21_string.h"

char *s21_strncpy(char *dest, const char *src, size_t n) {
  size_t i = 0;
  while (i < n && src[i]) {
    dest[i] = src[i];
    i++;
  }
  for (; i < n; i++) {
    dest[i] = '\0';
  }
  return dest;
}
