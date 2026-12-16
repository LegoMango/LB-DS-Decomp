/* 4 functions from 0x0211B3A0 to 0x0211C354 (main), found by ds-decomp. */
#include "common.h"

/* Metrowerks C library printf helpers (parse_format, long2str, longlong2str, double2hex). */

enum { left_justification = 0, right_justification = 1, zero_fill = 2 };

enum { only_minus = 0, sign_always = 1, space_holder = 2 };

enum {
    normal_argument = 0,
    char_argument = 1,
    short_argument = 2,
    long_argument = 3,
    long_long_argument = 4,
    wchar_argument = 5,
    intmax_argument = 6,
    size_t_argument = 7,
    ptrdiff_argument = 8,
    long_double_argument = 9
};

#ifndef PRINT_FORMAT_DEFINED
#define PRINT_FORMAT_DEFINED
typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;
#endif

typedef struct str4 str4;
typedef struct str5 str5;
typedef struct str6 str6;

extern unsigned short data_0213a4a4[];
extern char data_02150668[];
extern char data_02150670[];
extern char data_02150678[];
extern char data_02150680[];
extern char data_02150684[];
extern char data_02150688[];
extern char data_02150690[];
extern char data_02150698[];
extern char data_0215069c[];

typedef struct {
    char style;
    char unused;
    short digits;
} decform;

typedef struct {
    char sign;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unused;
    } sig;
} decimal;

void double_to_decimal(decform *form, double x, decimal *d);
double msl_fabs(double x);
char *printf_long2str(long num, char *buff, print_format format);

#define isdigit_(c) ((c) < 0 || (c) >= 128 ? 0 : (data_0213a4a4[(c)] & 8))

const char *func_0211b3a0(const char *format_string, char **arg, print_format *format) {
    print_format f;
    const char *s = format_string;
    int c;
    int flag_found;

    f.justification_options = right_justification;
    f.sign_options = only_minus;
    f.precision_specified = 0;
    f.alternate_form = 0;
    f.argument_options = normal_argument;
    f.field_width = 0;
    f.precision = 0;

    if ((c = *++s) == '%') {
        f.conversion_char = c;
        *format = f;
        return ++s;
    }

    for (;;) {
        flag_found = 1;
        switch (c) {
        case '-':
            f.justification_options = left_justification;
            break;
        case '+':
            f.sign_options = sign_always;
            break;
        case ' ':
            if (f.sign_options != sign_always) {
                f.sign_options = space_holder;
            }
            break;
        case '#':
            f.alternate_form = 1;
            break;
        case '0':
            if (f.justification_options != left_justification) {
                f.justification_options = zero_fill;
            }
            break;
        default:
            flag_found = 0;
            break;
        }
        if (flag_found) {
            c = *++s;
        } else {
            break;
        }
    }

    if (c == '*') {
        if ((f.field_width = *(int *)((*arg += 4) - 4)) < 0) {
            f.justification_options = left_justification;
            f.field_width = -f.field_width;
        }
        c = *++s;
    } else {
        while (isdigit_(c)) {
            f.field_width = (f.field_width * 10) + (c - '0');
            c = *++s;
        }
    }

    if (f.field_width > 509) {
        f.conversion_char = 255;
        *format = f;
        return s + 1;
    }

    if (c == '.') {
        f.precision_specified = 1;
        if ((c = *++s) == '*') {
            if ((f.precision = *(int *)((*arg += 4) - 4)) < 0) {
                f.precision_specified = 0;
            }
            c = *++s;
        } else {
            while (isdigit_(c)) {
                f.precision = (f.precision * 10) + (c - '0');
                c = *++s;
            }
        }
    }

    flag_found = 1;
    switch (c) {
    case 'h':
        f.argument_options = short_argument;
        if (s[1] == 'h') {
            f.argument_options = char_argument;
            c = *++s;
        }
        break;
    case 'l':
        f.argument_options = long_argument;
        if (s[1] == 'l') {
            f.argument_options = long_long_argument;
            c = *++s;
        }
        break;
    case 'L':
        f.argument_options = long_double_argument;
        break;
    case 'j':
        f.argument_options = intmax_argument;
        break;
    case 't':
        f.argument_options = ptrdiff_argument;
        break;
    case 'z':
        f.argument_options = size_t_argument;
        break;
    default:
        flag_found = 0;
        break;
    }
    if (flag_found) {
        c = *++s;
    }

    f.conversion_char = c;

    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (f.argument_options == long_double_argument) {
            f.conversion_char = 255;
            break;
        }
        if (!f.precision_specified) {
            f.precision = 1;
        } else if (f.justification_options == zero_fill) {
            f.justification_options = right_justification;
        }
        break;

    case 'f':
    case 'F':
        if (f.argument_options == short_argument || f.argument_options == intmax_argument || f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_argument || f.argument_options == long_long_argument) {
            f.conversion_char = 255;
            break;
        }
        if (!f.precision_specified) {
            f.precision = 6;
        }
        break;

    case 'a':
    case 'A':
        if (!f.precision_specified) {
            f.precision = 13;
        }
        if (f.argument_options == short_argument || f.argument_options == intmax_argument || f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_argument || f.argument_options == long_long_argument || f.argument_options == char_argument) {
            f.conversion_char = 255;
        }
        break;

    case 'g':
    case 'G':
        if (!f.precision) {
            f.precision = 1;
        }
        /* fall through */
    case 'e':
    case 'E':
        if (f.argument_options == short_argument || f.argument_options == intmax_argument || f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_argument || f.argument_options == long_long_argument || f.argument_options == char_argument) {
            f.conversion_char = 255;
            break;
        }
        if (!f.precision_specified) {
            f.precision = 6;
        }
        break;

    case 'p':
        f.conversion_char = 'x';
        f.alternate_form = 1;
        f.argument_options = long_argument;
        f.precision = 8;
        break;

    case 'c':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
            break;
        }
        if (f.precision_specified || f.argument_options != normal_argument) {
            f.conversion_char = 255;
        }
        break;

    case 's':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
            break;
        }
        if (f.argument_options != normal_argument) {
            f.conversion_char = 255;
        }
        break;

    case 'n':
        if (f.argument_options == long_double_argument) {
            f.conversion_char = 255;
        }
        break;

    default:
        f.conversion_char = 255;
        break;
    }

    *format = f;
    return s + 1;
}

/* printf_long2str: converts the 32-bit integer `value` into a NUL-terminated
   string written backwards into `buffer`, according to the printf spec `spec`.
   Same execution as printf_longlong2str, with 32-bit math. */
char *printf_long2str(long value, char *buffer, print_format spec) {
    unsigned long unsigned_value, base;
    char *p;
    int digit, digits;
    int negative = 0;

    unsigned_value = value;
    p = buffer;
    *--p = 0;
    digits = 0;

    if (!value && !spec.precision && !(spec.alternate_form && spec.conversion_char == 'o')) {
        return p;
    }

    switch (spec.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (value < 0) {
            if (value != 2147483648U) {
                unsigned_value = -value;
            }
            negative = 1;
        }
        break;

    case 'o':
        base = 8;
        spec.sign_options = only_minus;
        break;

    case 'u':
        base = 10;
        spec.sign_options = only_minus;
        break;

    case 'x':
    case 'X':
        base = 16;
        spec.sign_options = only_minus;
        break;
    }

    do {
        digit = unsigned_value % base;
        unsigned_value /= base;
        if (digit < 10) {
            digit += '0';
        } else if (spec.conversion_char == 'x') {
            digit += 'a' - 10;
        } else {
            digit += 'A' - 10;
        }
        *--p = digit;
        ++digits;
    } while (unsigned_value != 0);

    if (base == 8 && spec.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (spec.justification_options == zero_fill) {
        spec.precision = spec.field_width;
        if (negative || spec.sign_options != only_minus) {
            --spec.precision;
        }
        if (base == 16 && spec.alternate_form) {
            spec.precision -= 2;
        }
    }

    if (buffer - p + spec.precision > 509) {
        return 0;
    }

    while (digits < spec.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && spec.alternate_form) {
        *--p = spec.conversion_char;
        *--p = '0';
    }

    if (negative) {
        *--p = '-';
    } else if (spec.sign_options == sign_always) {
        *--p = '+';
    } else if (spec.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

/* printf_longlong2str: converts the 64-bit integer `value` into a NUL-terminated
   string written backwards into `buffer`, according to the printf spec `spec`.
   Same execution as the 32-bit long2str helper printf_long2str, with 64-bit math. */
char *printf_longlong2str(long long value, char *buffer, print_format spec) {
    unsigned long long unsigned_value, base;
    char *p;
    int digit, digits;
    int negative = 0;

    unsigned_value = value;
    p = buffer;
    *--p = 0;
    digits = 0;

    if (!value && !spec.precision && !(spec.alternate_form && spec.conversion_char == 'o')) {
        return p;
    }

    switch (spec.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (value < 0) {
            if (value != 9223372036854775808LL) {
                unsigned_value = -value;
            }
            negative = 1;
        }
        break;

    case 'o':
        base = 8;
        spec.sign_options = only_minus;
        break;

    case 'u':
        base = 10;
        spec.sign_options = only_minus;
        break;

    case 'x':
    case 'X':
        base = 16;
        spec.sign_options = only_minus;
        break;
    }

    do {
        digit = unsigned_value % base;
        unsigned_value /= base;
        if (digit < 10) {
            digit += '0';
        } else if (spec.conversion_char == 'x') {
            digit += 'a' - 10;
        } else {
            digit += 'A' - 10;
        }
        *--p = digit;
        ++digits;
    } while (unsigned_value != 0);

    if (base == 8 && spec.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (spec.justification_options == zero_fill) {
        spec.precision = spec.field_width;
        if (negative || spec.sign_options != only_minus) {
            --spec.precision;
        }
        if (base == 16 && spec.alternate_form) {
            spec.precision -= 2;
        }
    }

    if (buffer - p + spec.precision > 509) {
        return 0;
    }

    while (digits < spec.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && spec.alternate_form) {
        *--p = spec.conversion_char;
        *--p = '0';
    }

    if (negative) {
        *--p = '-';
    } else if (spec.sign_options == sign_always) {
        *--p = '+';
    } else if (spec.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

typedef struct str4 {
    char c[4];
} str4;
typedef struct str5 {
    char c[5];
} str5;
typedef struct str6 {
    char c[6];
} str6;

#define Q ((unsigned char *)&num)
int _deq(double, double);
