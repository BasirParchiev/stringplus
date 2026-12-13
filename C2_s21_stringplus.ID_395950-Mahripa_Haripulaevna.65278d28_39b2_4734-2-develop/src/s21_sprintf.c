#include "s21_string.h"

const char *parse_format(const char *format, format_spec *spec, va_list *args) {
  spec->flag_minus = 0;
  spec->flag_plus = 0;
  spec->flag_space = 0;
  spec->flag_zero = 0;
  spec->width = 0;
  spec->precision = -1;
  spec->length = 0;
  spec->specifier = 0;

  while (*format == '-' || *format == '+' || *format == ' ' || *format == '0') {
    if (*format == '-')
      spec->flag_minus = 1;
    else if (*format == '+')
      spec->flag_plus = 1;
    else if (*format == ' ')
      spec->flag_space = 1;
    else if (*format == '0')
      spec->flag_zero = 1;
    format++;
  }

  if (*format == '*') {
    spec->width = va_arg(*args, int);
    format++;
  } else {
    while (*format >= '0' && *format <= '9') {
      spec->width = spec->width * 10 + (*format - '0');
      format++;
    }
  }

  if (*format == '.') {
    spec->flag_zero = 0;
    format++;
    if (*format == '*') {
      spec->precision = va_arg(*args, int);
      format++;
    } else {
      spec->precision = 0;
      while (*format >= '0' && *format <= '9') {
        spec->precision = spec->precision * 10 + (*format - '0');
        format++;
      }
    }
  }

  if ((format[0] == 'h' && format[1] == 'h') ||
      (format[0] == 'l' && format[1] == 'l')) {
    spec->length = (format[0] == 'h') ? 11 : 22;  // Added: hh=11, ll=22
    format += 2;                                  // Added
  } else if (*format == 'h' || *format == 'l' || *format == 'L') {
    spec->length = (*format == 'h') ? 1 : (*format == 'l' ? 2 : 3);
    format++;
  }

  spec->specifier = *format++;
  return format;
}

void format_number(char **buffer, format_spec spec, long long num,
                   int is_signed) {
  char num_buf[64];
  char *p = num_buf + sizeof(num_buf) - 1;
  *p = '\0';

  int negative = is_signed && num < 0;
  unsigned long long abs_num =
      negative ? (unsigned long long)(-num) : (unsigned long long)num;

  do {
    *--p = '0' + (abs_num % 10);
    abs_num /= 10;
  } while (abs_num > 0);

  if (negative)
    *--p = '-';
  else if (spec.flag_plus)
    *--p = '+';
  else if (spec.flag_space)
    *--p = ' ';

  int num_len = (int)(num_buf + sizeof(num_buf) - 1 - p);
  int target_len = (spec.precision > num_len) ? spec.precision : num_len;
  while (num_len++ < target_len) *--p = '0';

  int pad = spec.width - (int)(num_buf + sizeof(num_buf) - 1 - p);
  char pad_char =
      (spec.flag_zero && spec.precision < 0 && !spec.flag_minus) ? '0' : ' ';

  if (!spec.flag_minus && pad > 0)
    while (pad-- > 0) *(*buffer)++ = pad_char;
  while (*p) *(*buffer)++ = *p++;
  if (spec.flag_minus && pad > 0)
    while (pad-- > 0) *(*buffer)++ = ' ';
}

void format_float(char **buffer, format_spec spec, double val) {
  char num_buf[128];
  int precision = (spec.precision >= 0) ? spec.precision : 6;

  int len = snprintf(num_buf, sizeof(num_buf), "%.*f", precision, val);
  if (len < 0) len = 0;
  if (len >= (int)sizeof(num_buf)) len = sizeof(num_buf) - 1;

  int pad = spec.width - len;
  char pad_char = (spec.flag_zero && !spec.flag_minus) ? '0' : ' ';

  if (!spec.flag_minus && pad > 0)
    while (pad-- > 0) *(*buffer)++ = pad_char;
  for (int i = 0; i < len; ++i) *(*buffer)++ = num_buf[i];
  if (spec.flag_minus && pad > 0)
    while (pad-- > 0) *(*buffer)++ = ' ';
}

void format_float_long_double(char **buffer, format_spec spec,
                              long double val) {
  char num_buf[128];
  int precision = (spec.precision >= 0) ? spec.precision : 6;

  int len = snprintf(num_buf, sizeof(num_buf), "%.*Lf", precision, val);
  if (len < 0) len = 0;
  if (len >= (int)sizeof(num_buf)) len = sizeof(num_buf) - 1;

  int pad = spec.width - len;
  char pad_char = (spec.flag_zero && !spec.flag_minus) ? '0' : ' ';

  if (!spec.flag_minus && pad > 0)
    while (pad-- > 0) *(*buffer)++ = pad_char;
  for (int i = 0; i < len; ++i) *(*buffer)++ = num_buf[i];
  if (spec.flag_minus && pad > 0)
    while (pad-- > 0) *(*buffer)++ = ' ';
}

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);
  char *buffer = str;

  while (*format) {
    if (*format != '%') {
      *buffer++ = *format++;
      continue;
    }

    if (format[1] == '\0') {
      *buffer++ = '%';
      break;
    }

    format_spec spec;
    const char *new_fmt = parse_format(format + 1, &spec, &args);
    format = new_fmt;

    switch (spec.specifier) {
      case 'd': {
        long long num;
        if (spec.length == 22)
          num = va_arg(args, long long);
        else if (spec.length == 2)
          num = va_arg(args, long);
        else
          num = va_arg(args, int);
        if (spec.length == 1) num = (short)num;
        format_number(&buffer, spec, num, 1);
        break;
      }

      case 'u': {
        unsigned long long num;
        if (spec.length == 22)
          num = va_arg(args, unsigned long long);
        else if (spec.length == 2)
          num = va_arg(args, unsigned long);
        else
          num = va_arg(args, unsigned int);
        if (spec.length == 1) num = (unsigned short)num;
        format_number(&buffer, spec, num, 0);
        break;
      }

      case 'f': {
        if (spec.length == 3) {
          long double val = va_arg(args, long double);
          format_float_long_double(&buffer, spec, val);
        } else {
          double val = va_arg(args, double);
          format_float(&buffer, spec, val);
        }
        break;
      }

      case 's': {
        char *s = va_arg(args, char *);
        if (!s) s = "(null)";
        int len = s21_strlen(s);
        if (spec.precision >= 0 && len > spec.precision) len = spec.precision;

        int pad = spec.width - len;
        if (!spec.flag_minus && pad > 0)
          while (pad-- > 0) *buffer++ = ' ';
        s21_memcpy(buffer, s, len);
        buffer += len;
        if (spec.flag_minus && pad > 0)
          while (pad-- > 0) *buffer++ = ' ';
        break;
      }

      case 'c': {
        char c = (char)va_arg(args, int);
        int pad = spec.width - 1;
        if (!spec.flag_minus && pad > 0)
          while (pad-- > 0) *buffer++ = ' ';
        *buffer++ = c;
        if (spec.flag_minus && pad > 0)
          while (pad-- > 0) *buffer++ = ' ';
        break;
      }

      case '%':
        *buffer++ = '%';
        break;

      default:
        *buffer++ = spec.specifier;
        break;
    }
  }

  *buffer = '\0';
  va_end(args);
  return buffer - str;
}
