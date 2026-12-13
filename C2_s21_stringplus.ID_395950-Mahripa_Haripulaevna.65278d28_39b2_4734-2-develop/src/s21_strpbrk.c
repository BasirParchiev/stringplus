#include "s21_string.h"

char *s21_strpbrk(const char *str1, const char *str2) {
  while (*str1) {
    for (const char *c = str2; *c; c++) {
      if (*str1 == *c) {
        return (char *)str1;
      }
    }
    str1++;
  }
  return NULL;
}
