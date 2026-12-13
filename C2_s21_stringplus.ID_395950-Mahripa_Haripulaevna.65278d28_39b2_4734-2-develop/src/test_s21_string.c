#include <check.h>
#include <float.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "../src/s21_string.h"
START_TEST(test_strlen_null) {
  size_t result = s21_strlen(NULL);
  ck_assert_uint_eq(result, 0);
}
END_TEST

START_TEST(test_flag_minus_padding_number) {
  char buf[128];
  s21_sprintf(buf, "%-6d", 42);
  ck_assert_str_eq(buf, "42    ");  // 42 + 4 пробела справа
}
END_TEST

START_TEST(test_flag_minus_padding_string) {
  char buf[128];
  s21_sprintf(buf, "%-10s", "abc");
  ck_assert_str_eq(buf, "abc       ");  // "abc" + 7 пробелов справа
}
END_TEST

START_TEST(test_float_default_precision) {
  char buf[128];
  s21_sprintf(buf, "%f", 3.14);
  ck_assert_str_eq(buf, "3.140000");
}
END_TEST

START_TEST(test_float_left_align_padding) {
  char buf[128];
  s21_sprintf(buf, "%-8.2f", 3.14);
  ck_assert_str_eq(buf, "3.14    ");
}
END_TEST

START_TEST(test_length_L_float) {
  char buf[128];
  long double val = 3.14L;
  s21_sprintf(buf, "%Lf", val);
  ck_assert_str_eq(buf, "3.140000");
}
END_TEST

START_TEST(test_flag_zero_width) {
  char buf[128];
  s21_sprintf(buf, "%05d", 42);
  ck_assert_str_eq(buf, "00042");
}
END_TEST

START_TEST(test_width_asterisk) {
  char buf[128];
  s21_sprintf(buf, "%*d", 6, 42);
  ck_assert_str_eq(buf, "    42");
}
END_TEST

START_TEST(test_precision_asterisk) {
  char buf[128];
  s21_sprintf(buf, "%.*d", 4, 42);
  ck_assert_str_eq(buf, "0042");
}
END_TEST

START_TEST(test_flag_space) {
  char buf[128];
  s21_sprintf(buf, "% d", 42);
  ck_assert_str_eq(buf, " 42");
}
END_TEST

START_TEST(test_flag_minus_padding) {
  char buf[128];
  s21_sprintf(buf, "%-5d", 42);
  ck_assert_str_eq(buf, "42   ");
}
END_TEST

START_TEST(test_format_percent_end) {
  char buf[128];
  s21_sprintf(buf, "abc%%");
  ck_assert_str_eq(buf, "abc%");
}
END_TEST

START_TEST(test_specifier_float) {
  char buf[128];
  s21_sprintf(buf, "%.2f", 3.14159);
  ck_assert_str_eq(buf, "3.14");
}
END_TEST

START_TEST(test_length_ll) {
  char buf[128];
  long long val = 123456789012345LL;
  s21_sprintf(buf, "%lld", val);
  ck_assert_str_eq(buf, "123456789012345");
}
END_TEST

START_TEST(test_length_hh) {
  char buf[128];
  char val = 120;
  s21_sprintf(buf, "%hhd", val);
  ck_assert_str_eq(buf, "120");
}
END_TEST

START_TEST(test_invalid_specifier) {
  char buf[128];
  s21_sprintf(buf, "%q", 42);  // q — не поддерживается
  ck_assert_str_eq(buf, "q");
}
END_TEST

START_TEST(test_d_specifier_basic) {
  char buf[100];
  s21_sprintf(buf, "%d", 42);
  ck_assert_str_eq(buf, "42");
}
END_TEST

START_TEST(test_d_specifier_flags) {
  char buf[100];
  s21_sprintf(buf, "%+d", 42);
  ck_assert_str_eq(buf, "+42");

  s21_sprintf(buf, "% d", 42);
  ck_assert_str_eq(buf, " 42");

  s21_sprintf(buf, "%+d", -42);
  ck_assert_str_eq(buf, "-42");

  s21_sprintf(buf, "% d", -42);
  ck_assert_str_eq(buf, "-42");
}
END_TEST

START_TEST(test_d_specifier_width) {
  char buf[100];
  s21_sprintf(buf, "%5d", 42);
  ck_assert_str_eq(buf, "   42");

  s21_sprintf(buf, "%-5d", 42);
  ck_assert_str_eq(buf, "42   ");
}
END_TEST

START_TEST(test_d_specifier_precision) {
  char buf[100];
  s21_sprintf(buf, "%.5d", 42);
  ck_assert_str_eq(buf, "00042");
}
END_TEST

START_TEST(test_d_specifier_length_hl) {
  char buf[100];
  short sh = -1234;
  long lg = 12345678;
  s21_sprintf(buf, "%hd", sh);
  ck_assert_str_eq(buf, "-1234");

  s21_sprintf(buf, "%ld", lg);
  ck_assert_str_eq(buf, "12345678");
}
END_TEST

START_TEST(test_u_specifier) {
  char buf[100];
  s21_sprintf(buf, "%u", 1234567890U);
  ck_assert_str_eq(buf, "1234567890");

  s21_sprintf(buf, "%hu", (unsigned short)65535);
  ck_assert_str_eq(buf, "65535");

  s21_sprintf(buf, "%lu", 4294967295UL);
  ck_assert_str_eq(buf, "4294967295");
}
END_TEST

START_TEST(test_s_specifier_basic) {
  char buf[100];
  s21_sprintf(buf, "%s", "hello");
  ck_assert_str_eq(buf, "hello");
}
END_TEST

START_TEST(test_s_specifier_width_precision) {
  char buf[100];
  s21_sprintf(buf, "%10.3s", "hello");
  ck_assert_str_eq(buf, "       hel");

  s21_sprintf(buf, "%-10.3s", "hello");
  ck_assert_str_eq(buf, "hel       ");
}
END_TEST

START_TEST(test_s_specifier_null) {
  char buf[100];
  char *null_str = NULL;
  s21_sprintf(buf, "%s", null_str);
  ck_assert_str_eq(buf, "(null)");
}
END_TEST

START_TEST(test_c_specifier_basic) {
  char buf[100];
  s21_sprintf(buf, "%c", 'A');
  ck_assert_str_eq(buf, "A");
}
END_TEST

START_TEST(test_c_specifier_with_width) {
  char buf[100];
  s21_sprintf(buf, "%5c", 'B');
  ck_assert_str_eq(buf, "    B");

  s21_sprintf(buf, "%-5c", 'B');
  ck_assert_str_eq(buf, "B    ");
}
END_TEST

START_TEST(test_percent_literal) {
  char buf[100];
  s21_sprintf(buf, "%%");
  ck_assert_str_eq(buf, "%");
}
END_TEST

// MEMCHR
START_TEST(memchr_1) {
  char str1[] = "abc";
  int c = 'a';
  size_t n = 3;
  ck_assert_ptr_eq(memchr(str1, c, n), s21_memchr(str1, c, n));
}
END_TEST

START_TEST(memchr_2) {
  char str1[] = "abc";
  int c = 'c';
  size_t n = 3;
  ck_assert_ptr_eq(memchr(str1, c, n), s21_memchr(str1, c, n));
}
END_TEST

START_TEST(memchr_3) {
  char str1[] = "abc";
  int c = 'd';
  size_t n = 3;
  ck_assert_ptr_eq(memchr(str1, c, n), s21_memchr(str1, c, n));
}
END_TEST

// MEMCMP
START_TEST(memcmp_1) {
  char str1[] = "abc";
  char str2[] = "abc";
  int n = 3;
  ck_assert_int_eq(memcmp(str1, str2, n), s21_memcmp(str1, str2, n));
}
END_TEST

START_TEST(memcmp_2) {
  char str1[] = "abcd";
  char str2[] = "abc";
  int n = 3;
  ck_assert_int_eq(memcmp(str1, str2, n), s21_memcmp(str1, str2, n));
}
END_TEST

START_TEST(memcmp_3) {
  char str1[] = "adc";
  char str2[] = "abc";
  int n = 3;
  ck_assert_int_eq(memcmp(str1, str2, n), s21_memcmp(str1, str2, n));
}
END_TEST

// MEMCPY
START_TEST(memcpy_1) {
  char str1[9] = "abc";
  char str2[] = "";
  char str3[9] = "abc";
  int n = 1;
  ck_assert_str_eq(memcpy(str1, str2, n), s21_memcpy(str3, str2, n));
}
END_TEST

START_TEST(memcpy_2) {
  char str1[9] = "ab\0c";
  char str2[] = "def";
  char str3[9] = "ab\0c";
  int n = 0;
  ck_assert_str_eq(memcpy(str1, str2, n), s21_memcpy(str3, str2, n));
}
END_TEST

START_TEST(memcpy_3) {
  char str1[9] = "";
  char str2[] = "";
  char str3[9] = "";
  int n = 1;
  ck_assert_str_eq(memcpy(str1, str2, n), s21_memcpy(str3, str2, n));
}
END_TEST

// MEMSET
START_TEST(memset_1) {
  char str1[] = "abcdefghij";
  char str2[] = "abcdefghij";
  int c = 'a';
  int n = 10;
  ck_assert_str_eq(memset(str1, c, n), s21_memset(str2, c, n));
}
END_TEST

START_TEST(memset_2) {
  char str1[] = "abcdefghij";
  char str2[] = "abcdefghij";
  int c = '2';
  int n = 0;
  ck_assert_str_eq(memset(str1, c, n), s21_memset(str2, c, n));
}
END_TEST

// STRNCAT
START_TEST(strncat_1) {
  char str1[9] = "abc";
  char str2[9] = "abc";
  char str3[] = "def";
  int n = 3;
  ck_assert_str_eq(strncat(str1, str3, n), s21_strncat(str2, str3, n));
}
END_TEST

START_TEST(strncat_2) {
  char str1[9] = "abc";
  char str2[9] = "abc";
  char str3[] = "def";
  int n = 1;
  ck_assert_str_eq(strncat(str1, str3, n), s21_strncat(str2, str3, n));
}
END_TEST

// STRCHR
START_TEST(strchr_1) {
  char str1[] = "abc";
  int n = 'a';
  ck_assert_ptr_eq(strchr(str1, n), s21_strchr(str1, n));
}
END_TEST

START_TEST(strchr_2) {
  char str1[] = "abc";
  int n = 'c';
  ck_assert_ptr_eq(strchr(str1, n), s21_strchr(str1, n));
}
END_TEST

START_TEST(strchr_3) {
  char str1[] = "abc";
  int n = 'd';
  ck_assert_ptr_eq(strchr(str1, n), s21_strchr(str1, n));
}
END_TEST

// STRNCMP
START_TEST(strncmp_branch_coverage) {
  ck_assert_int_ne(s21_strncmp("abc", "abd", 3), 0);

  ck_assert_int_eq(s21_strncmp("", "", 1), 0);

  ck_assert_int_ne(s21_strncmp("abc", "ab", 5), 0);

  ck_assert_int_ne(s21_strncmp("ab", "abc", 5), 0);

  ck_assert_int_eq(s21_strncmp("abc", "abc", 3), 0);

  ck_assert_int_eq(s21_strncmp("abc", "abc", 10), 0);
}
END_TEST

START_TEST(strncmp_1) {
  char str1[] = "abcd";
  char str2[] = "abcd";
  int n = 3;
  int s21 = s21_strncmp(str1, str2, n);
  int s00 = strncmp(str1, str2, n);
  if (s21 > 1) {
    s21 = 1;
  }
  if (s21 < -1) {
    s21 = -1;
  }
  if (s00 > 1) {
    s00 = 1;
  }
  if (s00 < -1) {
    s00 = -1;
  }
  ck_assert_int_eq(s21, s00);
}
END_TEST

START_TEST(strncmp_2) {
  char str1[] = "abcd";
  char str2[] = "abcd";
  int n = 4;
  int s21 = s21_strncmp(str1, str2, n);
  int s00 = strncmp(str1, str2, n);
  if (s21 > 1) {
    s21 = 1;
  }
  if (s21 < -1) {
    s21 = -1;
  }
  if (s00 > 1) {
    s00 = 1;
  }
  if (s00 < -1) {
    s00 = -1;
  }
  ck_assert_int_eq(s21, s00);
}
END_TEST

START_TEST(strncmp_3) {
  char str1[] = "abcd";
  char str2[] = "abcd";
  int n = 0;
  int s21 = s21_strncmp(str1, str2, n);
  int s00 = strncmp(str1, str2, n);
  if (s21 > 1) {
    s21 = 1;
  }
  if (s21 < -1) {
    s21 = -1;
  }
  if (s00 > 1) {
    s00 = 1;
  }
  if (s00 < -1) {
    s00 = -1;
  }
  ck_assert_int_eq(s21, s00);
}
END_TEST

START_TEST(strncmp_null_termination_left) {
  char *a = "abc";
  char *b = "abcd";
  int result = s21_strncmp(a, b, 4);
  ck_assert_int_lt(result, 0);
}
END_TEST

START_TEST(strncmp_null_termination_right) {
  char *a = "abcd";
  char *b = "abc";
  int result = s21_strncmp(a, b, 4);
  ck_assert_int_gt(result, 0);
}
END_TEST

START_TEST(strncmp_diff_before_null) {
  char *a = "abx";
  char *b = "abc";
  int result = s21_strncmp(a, b, 3);
  ck_assert_int_gt(result, 0);
}
END_TEST

// STRNCPY
START_TEST(strncpy_1) {
  char str1[9] = "abc";
  char str2[] = "def";
  char str3[9] = "abc";
  size_t n = 5;
  ck_assert_str_eq(strncpy(str1, str2, n), s21_strncpy(str3, str2, n));
}
END_TEST

START_TEST(strncpy_2) {
  char str1[9] = "abc";
  char str2[] = "def";
  char str3[9] = "abc";
  size_t n = 1;
  ck_assert_str_eq(strncpy(str1, str2, n), s21_strncpy(str3, str2, n));
}
END_TEST

START_TEST(strncpy_3) {
  char str1[9] = "abc";
  char str2[] = "def";
  char str3[9] = "abc";
  size_t n = 0;
  ck_assert_str_eq(strncpy(str1, str2, n), s21_strncpy(str3, str2, n));
}
END_TEST

// STRCSPN
START_TEST(strcspn_1) {
  char str1[] = "abc";
  char str2[] = "abc";
  ck_assert_int_eq(strcspn(str1, str2), s21_strcspn(str1, str2));
}
END_TEST

START_TEST(strcspn_2) {
  char str1[] = "abc";
  char str2[] = "dif";
  ck_assert_int_eq(strcspn(str1, str2), s21_strcspn(str1, str2));
}
END_TEST

START_TEST(strcspn_3) {
  char str1[] = "abc";
  char str2[] = "adi";
  ck_assert_int_eq(strcspn(str1, str2), s21_strcspn(str1, str2));
}
END_TEST

// STRLEN
START_TEST(strlen_1) {
  char str1[] = "abcde";
  ck_assert_int_eq(strlen(str1), s21_strlen(str1));
}
END_TEST

START_TEST(strlen_2) {
  char str1[] = "";
  ck_assert_int_eq(strlen(str1), s21_strlen(str1));
}
END_TEST

START_TEST(strlen_3) {
  char str1[] = "a b c";
  ck_assert_int_eq(strlen(str1), s21_strlen(str1));
}
END_TEST

// STRPBRK
START_TEST(strpbrk_1) {
  char str1[] = "this is a test";
  char str2[] = "this";
  ck_assert_ptr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(strpbrk_2) {
  char str1[] = "this is a test";
  char str2[] = "abc";
  ck_assert_ptr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(strpbrk_no_match) {
  char str1[] = "abc";
  char str2[] = "xyz";
  char *std = strpbrk(str1, str2);
  char *s21 = s21_strpbrk(str1, str2);

  if (std == NULL && s21 == NULL)
    ck_assert_ptr_eq(s21, std);  // обе NULL — корректно
  else
    ck_assert_str_eq(s21, std);  // если что-то не NULL, сравниваем строки
}
END_TEST

// STRCHR
START_TEST(strrchr_1) {
  char str1[] = "abc";
  int n = 'a';
  ck_assert_ptr_eq(strrchr(str1, n), s21_strrchr(str1, n));
}
END_TEST

START_TEST(strrchr_2) {
  char str1[] = "abc";
  int n = 'c';
  ck_assert_ptr_eq(strrchr(str1, n), s21_strrchr(str1, n));
}
END_TEST

START_TEST(strrchr_3) {
  char str1[] = "abc";
  int n = 'd';
  ck_assert_ptr_eq(strrchr(str1, n), s21_strrchr(str1, n));
}
END_TEST

// STRSTR
START_TEST(strstr_1) {
  char str1[] = "abc";
  char str2[] = "abc";
  ck_assert_ptr_eq(strstr(str1, str2), s21_strstr(str1, str2));
}
END_TEST

START_TEST(strstr_2) {
  char str1[] = "abc";
  char str2[] = "dif";
  ck_assert_ptr_eq(strstr(str1, str2), s21_strstr(str1, str2));
}
END_TEST

START_TEST(strstr_3) {
  char str1[] = "abc";
  char str2[] = "ab";
  ck_assert_ptr_eq(strstr(str1, str2), s21_strstr(str1, str2));
}
END_TEST

START_TEST(strstr_4) {
  char str1[] = "abc";
  char str2[] = "bc";
  ck_assert_ptr_eq(strstr(str1, str2), s21_strstr(str1, str2));
}
END_TEST

// STRTOK
START_TEST(strtok_1) {
  char str1[] = "abc";
  char str3[] = "abc";
  char str2[] = "b";
  ck_assert_str_eq(strtok(str1, str2), s21_strtok(str3, str2));
}
END_TEST

START_TEST(strtok_2) {
  char str1[] = "abcbabcbabc";
  char str3[] = "abcbabcbabc";
  char str2[] = "b";
  ck_assert_str_eq(strtok(str1, str2), s21_strtok(str3, str2));
}
END_TEST

START_TEST(strtok_3) {
  char str1[] = "abbbbc";
  char str3[] = "abbbbc";
  char str2[] = "b";
  ck_assert_str_eq(strtok(str1, str2), s21_strtok(str3, str2));
}
END_TEST

START_TEST(strtok_4) {
  char str1[] = "";
  char str3[] = "";
  char str2[] = "b";

  char *std = strtok(str1, str2);
  char *s21 = s21_strtok(str3, str2);

  if (std == NULL && s21 == NULL) {
    ck_assert_ptr_eq(s21, std);  // обе NULL — ок
  } else {
    ck_assert_str_eq(s21, std);  // иначе сравнение строк
  }
}
END_TEST

START_TEST(strtok_5) {
  char str1[] = "abc";
  char str3[] = "abc";
  char str2[] = "";
  ck_assert_str_eq(strtok(str1, str2), s21_strtok(str3, str2));
}
END_TEST

START_TEST(strtok_empty_string) {
  char str1[] = "";
  char str2[] = "";
  ck_assert_ptr_eq(s21_strtok(str1, str2), strtok(str1, str2));
}
END_TEST

START_TEST(strtok_all_delims) {
  char str1[] = ";;;;;;";
  char str2[] = ";;;;;;";
  char delim[] = ";";
  ck_assert_ptr_eq(s21_strtok(str1, delim), strtok(str2, delim));
}
END_TEST

START_TEST(strtok_null_input_then_continue) {
  char str1[] = "a,b,c";
  char *p1 = s21_strtok(str1, ",");
  ck_assert_str_eq(p1, "a");
  char *p2 = s21_strtok(NULL, ",");
  ck_assert_str_eq(p2, "b");
  char *p3 = s21_strtok(NULL, ",");
  ck_assert_str_eq(p3, "c");
  char *p4 = s21_strtok(NULL, ",");
  ck_assert_ptr_eq(p4, NULL);
}
END_TEST

START_TEST(strtok_no_delimiters_in_str) {
  char str1[] = "abc";
  char str2[] = "abc";
  char delim[] = ";";
  ck_assert_str_eq(s21_strtok(str1, delim), strtok(str2, delim));
}
END_TEST

START_TEST(sprintf_percent_in_middle) {
  char buf[100];
  s21_sprintf(buf, "start%%end");
  ck_assert_str_eq(buf, "start%end");
}
END_TEST

START_TEST(sprintf_unknown_specifier) {
  char buf[100];
  s21_sprintf(buf, "%q", 123);  // неизвестный спецификатор
  ck_assert_str_eq(buf, "q");  // поведение твоей реализации
}
END_TEST

START_TEST(strchr_null_char) {
  char *s = "abc";
  ck_assert_ptr_eq(s21_strchr(s, '\0'), strchr(s, '\0'));
}
END_TEST

START_TEST(strncat_n_zero) {
  char a[10] = "abc";
  char b[10] = "abc";
  ck_assert_str_eq(s21_strncat(a, "def", 0), strncat(b, "def", 0));
}
END_TEST

START_TEST(strrchr_null_char) {
  char *s = "abc";
  ck_assert_ptr_eq(s21_strrchr(s, '\0'), strrchr(s, '\0'));
}
END_TEST

START_TEST(strstr_empty_needle) {
  char *hay = "abc";
  char *ndl = "";
  ck_assert_ptr_eq(s21_strstr(hay, ndl), strstr(hay, ndl));
}
END_TEST

START_TEST(strerror_0) {
  int i = 0;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_1) {
  int i = 1;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_2) {
  int i = 2;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_3) {
  int i = 3;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_4) {
  int i = 4;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_5) {
  int i = 5;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_6) {
  int i = 6;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_7) {
  int i = 7;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_8) {
  int i = 8;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_9) {
  int i = 9;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_10) {
  int i = 10;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_11) {
  int i = 11;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_12) {
  int i = 12;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_13) {
  int i = 13;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_14) {
  int i = 14;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_15) {
  int i = 15;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_16) {
  int i = 16;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_17) {
  int i = 17;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_18) {
  int i = 18;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_19) {
  int i = 19;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_20) {
  int i = 20;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_21) {
  int i = 21;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_22) {
  int i = 22;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_23) {
  int i = 23;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_24) {
  int i = 24;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_25) {
  int i = 25;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_26) {
  int i = 26;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_27) {
  int i = 27;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_28) {
  int i = 28;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_29) {
  int i = 29;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_30) {
  int i = 30;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_31) {
  int i = 31;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_32) {
  int i = 32;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_33) {
  int i = 33;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_34) {
  int i = 34;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_35) {
  int i = 35;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_36) {
  int i = 36;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_37) {
  int i = 37;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_38) {
  int i = 38;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_39) {
  int i = 39;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_40) {
  int i = 40;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_41) {
  int i = 41;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_42) {
  int i = 42;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_43) {
  int i = 43;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_44) {
  int i = 44;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_45) {
  int i = 45;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_46) {
  int i = 46;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_47) {
  int i = 47;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_48) {
  int i = 48;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_49) {
  int i = 49;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_50) {
  int i = 50;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_51) {
  int i = 51;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_52) {
  int i = 52;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_53) {
  int i = 53;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_54) {
  int i = 54;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_55) {
  int i = 55;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_56) {
  int i = 56;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_57) {
  int i = 57;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_58) {
  int i = 58;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_59) {
  int i = 59;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_60) {
  int i = 60;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_61) {
  int i = 61;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_62) {
  int i = 62;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_63) {
  int i = 63;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_64) {
  int i = 64;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_65) {
  int i = 65;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_66) {
  int i = 66;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_67) {
  int i = 67;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_68) {
  int i = 68;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_69) {
  int i = 69;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_70) {
  int i = 70;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_71) {
  int i = 71;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_72) {
  int i = 72;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_73) {
  int i = 73;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_74) {
  int i = 74;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_75) {
  int i = 75;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_76) {
  int i = 76;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_77) {
  int i = 77;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_78) {
  int i = 78;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_79) {
  int i = 79;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_80) {
  int i = 80;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_81) {
  int i = 81;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_82) {
  int i = 82;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_83) {
  int i = 83;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_84) {
  int i = 84;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_85) {
  int i = 85;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_86) {
  int i = 86;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_87) {
  int i = 87;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_88) {
  int i = 88;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_89) {
  int i = 89;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_90) {
  int i = 90;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_91) {
  int i = 91;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_92) {
  int i = 92;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_93) {
  int i = 93;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_94) {
  int i = 94;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_95) {
  int i = 95;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_96) {
  int i = 96;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_97) {
  int i = 97;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_98) {
  int i = 98;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_99) {
  int i = 99;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_100) {
  int i = 100;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_101) {
  int i = 101;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_102) {
  int i = 102;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_103) {
  int i = 103;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_104) {
  int i = 104;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_105) {
  int i = 105;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_106) {
  int i = 106;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_107) {
  int i = 107;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_108) {
  int i = 108;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_109) {
  int i = 109;
  ck_assert_str_eq(strerror(i), s21_strerror(i));
}
END_TEST

START_TEST(strerror_unknown) {
  int err = 1337;
  char *actual = s21_strerror(err);
  char expected[128];
  sprintf(expected, "Unknown error %d", err);  // без двоеточия
  ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(to_lower_null_input) {
  ck_assert_ptr_eq(s21_to_lower(s21_NULL), NULL);
}
END_TEST

START_TEST(to_lower_basic) {
  char *res = s21_to_lower("ABCxyz");
  ck_assert_str_eq(res, "abcxyz");
  free(res);
}
END_TEST

START_TEST(to_lower_no_alpha) {
  char *res = s21_to_lower("123_-=!");
  ck_assert_str_eq(res, "123_-=!");
  free(res);
}
END_TEST

START_TEST(to_lower_empty) {
  char *res = s21_to_lower("");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(to_upper_null_input) {
  ck_assert_ptr_eq(s21_to_upper(s21_NULL), NULL);
}
END_TEST

START_TEST(to_upper_basic) {
  char *res = s21_to_upper("abcXYZ");
  ck_assert_str_eq(res, "ABCXYZ");
  free(res);
}
END_TEST

START_TEST(to_upper_no_alpha) {
  char *res = s21_to_upper("123_-=!");
  ck_assert_str_eq(res, "123_-=!");
  free(res);
}
END_TEST

START_TEST(to_upper_empty) {
  char *res = s21_to_upper("");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(insert_null_src) {
  ck_assert_ptr_eq(s21_insert(NULL, "abc", 0), NULL);
}
END_TEST

START_TEST(insert_null_str) {
  ck_assert_ptr_eq(s21_insert("abc", NULL, 0), NULL);
}
END_TEST

START_TEST(insert_index_out_of_bounds) {
  ck_assert_ptr_eq(s21_insert("abc", "x", 999), NULL);
}
END_TEST

START_TEST(insert_at_beginning) {
  char *res = s21_insert("bc", "a", 0);
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(insert_in_middle) {
  char *res = s21_insert("ac", "b", 1);
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(insert_at_end) {
  char *res = s21_insert("ab", "c", 2);
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(insert_empty_str) {
  char *res = s21_insert("abc", "", 1);
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(insert_into_empty_src) {
  char *res = s21_insert("", "abc", 0);
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(trim_null_src) { ck_assert_ptr_eq(s21_trim(NULL, " "), NULL); }
END_TEST

START_TEST(trim_null_trimchars) {
  char *res = s21_trim(" \t abc \n ", NULL);
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(trim_left_spaces) {
  char *res = s21_trim("   abc", " ");
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(trim_right_spaces) {
  char *res = s21_trim("abc   ", " ");
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(trim_both_sides) {
  char *res = s21_trim("  abc  ", " ");
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(trim_no_trim_needed) {
  char *res = s21_trim("abc", " ");
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(trim_only_trimchars) {
  char *res = s21_trim("     ", " ");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(trim_empty_string) {
  char *res = s21_trim("", " ");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

int main(void) {
  Suite *s1 = suite_create("Core");
  TCase *tc1_1 = tcase_create("Core");
  SRunner *sr = srunner_create(s1);
  int nf;
  tcase_add_test(tc1_1, test_strlen_null);
  tcase_add_test(tc1_1, test_flag_minus_padding_number);
  tcase_add_test(tc1_1, test_flag_minus_padding_string);
  tcase_add_test(tc1_1, test_d_specifier_basic);
  tcase_add_test(tc1_1, test_float_default_precision);
  tcase_add_test(tc1_1, test_float_left_align_padding);
  tcase_add_test(tc1_1, test_length_L_float);
  tcase_add_test(tc1_1, test_d_specifier_flags);
  tcase_add_test(tc1_1, test_d_specifier_width);
  tcase_add_test(tc1_1, test_d_specifier_precision);
  tcase_add_test(tc1_1, test_d_specifier_length_hl);
  tcase_add_test(tc1_1, test_u_specifier);
  tcase_add_test(tc1_1, test_s_specifier_basic);
  tcase_add_test(tc1_1, test_s_specifier_width_precision);
  tcase_add_test(tc1_1, test_s_specifier_null);
  tcase_add_test(tc1_1, test_c_specifier_basic);
  tcase_add_test(tc1_1, test_c_specifier_with_width);
  tcase_add_test(tc1_1, test_percent_literal);
  tcase_add_test(tc1_1, test_flag_zero_width);
  tcase_add_test(tc1_1, test_width_asterisk);
  tcase_add_test(tc1_1, test_precision_asterisk);
  tcase_add_test(tc1_1, test_flag_space);
  tcase_add_test(tc1_1, test_flag_minus_padding);
  tcase_add_test(tc1_1, test_format_percent_end);
  tcase_add_test(tc1_1, test_specifier_float);
  tcase_add_test(tc1_1, test_length_ll);
  tcase_add_test(tc1_1, test_length_hh);
  tcase_add_test(tc1_1, test_invalid_specifier);
  tcase_add_test(tc1_1, memchr_1);
  tcase_add_test(tc1_1, memchr_2);
  tcase_add_test(tc1_1, memchr_3);
  tcase_add_test(tc1_1, memcmp_1);
  tcase_add_test(tc1_1, memcmp_2);
  tcase_add_test(tc1_1, memcmp_3);
  tcase_add_test(tc1_1, memcpy_1);
  tcase_add_test(tc1_1, memcpy_2);
  tcase_add_test(tc1_1, memcpy_3);
  tcase_add_test(tc1_1, memset_1);
  tcase_add_test(tc1_1, memset_2);
  tcase_add_test(tc1_1, strncat_1);
  tcase_add_test(tc1_1, strncat_2);
  tcase_add_test(tc1_1, strncat_1);
  tcase_add_test(tc1_1, strncat_2);
  tcase_add_test(tc1_1, strchr_1);
  tcase_add_test(tc1_1, strchr_2);
  tcase_add_test(tc1_1, strchr_3);
  tcase_add_test(tc1_1, strncmp_1);
  tcase_add_test(tc1_1, strncmp_2);
  tcase_add_test(tc1_1, strncmp_3);
  tcase_add_test(tc1_1, strncmp_branch_coverage);
  tcase_add_test(tc1_1, strncpy_1);
  tcase_add_test(tc1_1, strncpy_2);
  tcase_add_test(tc1_1, strncpy_3);
  tcase_add_test(tc1_1, strcspn_1);
  tcase_add_test(tc1_1, strcspn_2);
  tcase_add_test(tc1_1, strcspn_3);
  tcase_add_test(tc1_1, strlen_1);
  tcase_add_test(tc1_1, strlen_2);
  tcase_add_test(tc1_1, strlen_3);
  tcase_add_test(tc1_1, strpbrk_1);
  tcase_add_test(tc1_1, strpbrk_2);
  tcase_add_test(tc1_1, strpbrk_no_match);
  tcase_add_test(tc1_1, strrchr_1);
  tcase_add_test(tc1_1, strrchr_2);
  tcase_add_test(tc1_1, strrchr_3);
  tcase_add_test(tc1_1, strstr_1);
  tcase_add_test(tc1_1, strstr_2);
  tcase_add_test(tc1_1, strstr_3);
  tcase_add_test(tc1_1, strstr_4);
  tcase_add_test(tc1_1, strtok_1);
  tcase_add_test(tc1_1, strtok_2);
  tcase_add_test(tc1_1, strtok_3);
  tcase_add_test(tc1_1, strtok_4);
  tcase_add_test(tc1_1, strtok_5);
  tcase_add_test(tc1_1, strtok_empty_string);
  tcase_add_test(tc1_1, strtok_all_delims);
  tcase_add_test(tc1_1, strtok_null_input_then_continue);
  tcase_add_test(tc1_1, strtok_no_delimiters_in_str);
  tcase_add_test(tc1_1, strncmp_null_termination_left);
  tcase_add_test(tc1_1, strncmp_null_termination_right);
  tcase_add_test(tc1_1, strncmp_diff_before_null);
  tcase_add_test(tc1_1, sprintf_percent_in_middle);
  tcase_add_test(tc1_1, sprintf_unknown_specifier);
  tcase_add_test(tc1_1, strchr_null_char);
  tcase_add_test(tc1_1, strrchr_null_char);
  tcase_add_test(tc1_1, strncat_n_zero);
  tcase_add_test(tc1_1, strstr_empty_needle);
  tcase_add_test(tc1_1, strtok_no_delimiters_in_str);

  tcase_add_test(tc1_1, to_lower_null_input);
  tcase_add_test(tc1_1, to_lower_basic);
  tcase_add_test(tc1_1, to_lower_no_alpha);
  tcase_add_test(tc1_1, to_lower_empty);
  tcase_add_test(tc1_1, to_upper_null_input);
  tcase_add_test(tc1_1, to_upper_basic);
  tcase_add_test(tc1_1, to_upper_no_alpha);
  tcase_add_test(tc1_1, to_upper_empty);
  tcase_add_test(tc1_1, insert_null_src);
  tcase_add_test(tc1_1, insert_null_str);
  tcase_add_test(tc1_1, insert_index_out_of_bounds);
  tcase_add_test(tc1_1, insert_at_beginning);
  tcase_add_test(tc1_1, insert_in_middle);
  tcase_add_test(tc1_1, insert_at_end);
  tcase_add_test(tc1_1, insert_empty_str);
  tcase_add_test(tc1_1, insert_into_empty_src);
  tcase_add_test(tc1_1, trim_null_src);
  tcase_add_test(tc1_1, trim_null_trimchars);
  tcase_add_test(tc1_1, trim_left_spaces);
  tcase_add_test(tc1_1, trim_right_spaces);
  tcase_add_test(tc1_1, trim_both_sides);
  tcase_add_test(tc1_1, trim_no_trim_needed);
  tcase_add_test(tc1_1, trim_only_trimchars);
  tcase_add_test(tc1_1, trim_empty_string);

  suite_add_tcase(s1, tc1_1);
  tcase_add_test(tc1_1, strerror_unknown);
  tcase_add_test(tc1_1, strerror_0);
  tcase_add_test(tc1_1, strerror_1);
  tcase_add_test(tc1_1, strerror_2);
  tcase_add_test(tc1_1, strerror_3);
  tcase_add_test(tc1_1, strerror_4);
  tcase_add_test(tc1_1, strerror_5);
  tcase_add_test(tc1_1, strerror_6);
  tcase_add_test(tc1_1, strerror_7);
  tcase_add_test(tc1_1, strerror_8);
  tcase_add_test(tc1_1, strerror_9);
  tcase_add_test(tc1_1, strerror_10);
  tcase_add_test(tc1_1, strerror_11);
  tcase_add_test(tc1_1, strerror_12);
  tcase_add_test(tc1_1, strerror_13);
  tcase_add_test(tc1_1, strerror_14);
  tcase_add_test(tc1_1, strerror_15);
  tcase_add_test(tc1_1, strerror_16);
  tcase_add_test(tc1_1, strerror_17);
  tcase_add_test(tc1_1, strerror_18);
  tcase_add_test(tc1_1, strerror_19);
  tcase_add_test(tc1_1, strerror_20);
  tcase_add_test(tc1_1, strerror_21);
  tcase_add_test(tc1_1, strerror_22);
  tcase_add_test(tc1_1, strerror_23);
  tcase_add_test(tc1_1, strerror_24);
  tcase_add_test(tc1_1, strerror_25);
  tcase_add_test(tc1_1, strerror_26);
  tcase_add_test(tc1_1, strerror_27);
  tcase_add_test(tc1_1, strerror_28);
  tcase_add_test(tc1_1, strerror_29);
  tcase_add_test(tc1_1, strerror_30);
  tcase_add_test(tc1_1, strerror_31);
  tcase_add_test(tc1_1, strerror_32);
  tcase_add_test(tc1_1, strerror_33);
  tcase_add_test(tc1_1, strerror_34);
  tcase_add_test(tc1_1, strerror_35);
  tcase_add_test(tc1_1, strerror_36);
  tcase_add_test(tc1_1, strerror_37);
  tcase_add_test(tc1_1, strerror_38);
  tcase_add_test(tc1_1, strerror_39);
  tcase_add_test(tc1_1, strerror_40);
  tcase_add_test(tc1_1, strerror_41);
  tcase_add_test(tc1_1, strerror_42);
  tcase_add_test(tc1_1, strerror_43);
  tcase_add_test(tc1_1, strerror_44);
  tcase_add_test(tc1_1, strerror_45);
  tcase_add_test(tc1_1, strerror_46);
  tcase_add_test(tc1_1, strerror_47);
  tcase_add_test(tc1_1, strerror_48);
  tcase_add_test(tc1_1, strerror_49);
  tcase_add_test(tc1_1, strerror_50);
  tcase_add_test(tc1_1, strerror_51);
  tcase_add_test(tc1_1, strerror_52);
  tcase_add_test(tc1_1, strerror_53);
  tcase_add_test(tc1_1, strerror_54);
  tcase_add_test(tc1_1, strerror_55);
  tcase_add_test(tc1_1, strerror_56);
  tcase_add_test(tc1_1, strerror_57);
  tcase_add_test(tc1_1, strerror_58);
  tcase_add_test(tc1_1, strerror_59);
  tcase_add_test(tc1_1, strerror_60);
  tcase_add_test(tc1_1, strerror_61);
  tcase_add_test(tc1_1, strerror_62);
  tcase_add_test(tc1_1, strerror_63);
  tcase_add_test(tc1_1, strerror_64);
  tcase_add_test(tc1_1, strerror_65);
  tcase_add_test(tc1_1, strerror_66);
  tcase_add_test(tc1_1, strerror_67);
  tcase_add_test(tc1_1, strerror_68);
  tcase_add_test(tc1_1, strerror_69);
  tcase_add_test(tc1_1, strerror_70);
  tcase_add_test(tc1_1, strerror_71);
  tcase_add_test(tc1_1, strerror_72);
  tcase_add_test(tc1_1, strerror_73);
  tcase_add_test(tc1_1, strerror_74);
  tcase_add_test(tc1_1, strerror_75);
  tcase_add_test(tc1_1, strerror_76);
  tcase_add_test(tc1_1, strerror_77);
  tcase_add_test(tc1_1, strerror_78);
  tcase_add_test(tc1_1, strerror_79);
  tcase_add_test(tc1_1, strerror_80);
  tcase_add_test(tc1_1, strerror_81);
  tcase_add_test(tc1_1, strerror_82);
  tcase_add_test(tc1_1, strerror_83);
  tcase_add_test(tc1_1, strerror_84);
  tcase_add_test(tc1_1, strerror_85);
  tcase_add_test(tc1_1, strerror_86);
  tcase_add_test(tc1_1, strerror_87);
  tcase_add_test(tc1_1, strerror_88);
  tcase_add_test(tc1_1, strerror_89);
  tcase_add_test(tc1_1, strerror_90);
  tcase_add_test(tc1_1, strerror_91);
  tcase_add_test(tc1_1, strerror_92);
  tcase_add_test(tc1_1, strerror_93);
  tcase_add_test(tc1_1, strerror_94);
  tcase_add_test(tc1_1, strerror_95);
  tcase_add_test(tc1_1, strerror_96);
  tcase_add_test(tc1_1, strerror_97);
  tcase_add_test(tc1_1, strerror_98);
  tcase_add_test(tc1_1, strerror_99);
  tcase_add_test(tc1_1, strerror_100);
  tcase_add_test(tc1_1, strerror_101);
  tcase_add_test(tc1_1, strerror_102);
  tcase_add_test(tc1_1, strerror_103);
  tcase_add_test(tc1_1, strerror_104);
  tcase_add_test(tc1_1, strerror_105);
  tcase_add_test(tc1_1, strerror_106);
  tcase_add_test(tc1_1, strerror_107);
  tcase_add_test(tc1_1, strerror_108);
  tcase_add_test(tc1_1, strerror_109);
  tcase_add_test(tc1_1, strerror_unknown);
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_VERBOSE);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  return nf == 0 ? 0 : 1;
}
