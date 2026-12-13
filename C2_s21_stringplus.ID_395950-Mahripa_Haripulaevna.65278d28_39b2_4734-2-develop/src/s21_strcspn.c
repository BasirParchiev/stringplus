#include "s21_string.h"

size_t s21_strcspn(const char *str1, const char *str2) {
  size_t count = 0;
  while (*str1) {
    for (const char *c = str2; *c; c++) {
      if (*str1 == *c) return count;
    }
    str1++;
    count++;
  }
  return count;
}
