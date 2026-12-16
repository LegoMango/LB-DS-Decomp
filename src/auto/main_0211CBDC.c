/* 17 functions from 0x0211CBDC to 0x0211DACC (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_stdout_file;
extern M2C_UNK g_printf_mutex;
extern M2C_UNK g_msl_thread_state;
extern M2C_UNK g_mutex_owners;
extern M2C_UNK g_mutex_recursion_counts;

/* Same execution as the original: the only differences are the switch
   lowering (ROM builds the integer jump table over 'd'..'u' and tests 'x'
   separately; we cover 'd'..'x' in one table) and the out/len register
   colouring (r7/r6 vs r6/r7). All %n store widths now match the ROM. */
u32 msl_formatter(s32 (*write)(void *, void *, s32), void *context, s8 *format, char *argList) {
    s32 msl_strlen(s8 *);
    s8 *msl_strchr(const s8 *, s32);
    const s8 *func_0211b3a0(const s8 *, char **, print_format *);
    s8 *func_0211b930(s32, s8 *, print_format);
    s8 *func_0211bb7c(s64, s8 *, print_format);
    s8 *func_0211c478(f64, s8 *, print_format);
    s8 *func_0211be78(f64, s8 *, print_format);
    s32 func_0211b1ec(void *, void *, s32);
    s8 *msl_memchr(s8 *, s32, s32);
    extern u8 data_021506a0, data_021506a4;
    s8 buffer[512];
    print_format spec;
    s8 pad = ' ';
    s8 blank;
    s64 ll_val;
    s8 *end;
    s8 *out;
    s32 len;
    s32 count;
    s32 value;
    f64 dval;
    char *p;
    s32 total = 0;

    while (*format != 0) {
        end = msl_strchr(format, '%');
        if (end == 0) {
            len = msl_strlen(format);
            total += len;
            if (len != 0 && write(context, format, len) == 0) {
                return -1;
            }
            break;
        }
        len = end - format;
        total += len;
        if (len != 0) {
            if (write(context, format, len) == 0) {
                return -1;
            }
        }
        format = (s8 *)func_0211b3a0(end, &argList, &spec);
        switch (spec.conversion_char) {
        case 'd':
        case 'i':
            if (spec.argument_options == 3) {
                value = va_arg(argList, long);
            } else if (spec.argument_options == 4) {
                ll_val = va_arg(argList, s64);
            } else if (spec.argument_options == 6) {
                ll_val = va_arg(argList, s64);
            } else if (spec.argument_options == 7) {
                value = va_arg(argList, unsigned long);
            } else if (spec.argument_options == 8) {
                value = va_arg(argList, long);
            } else {
                value = va_arg(argList, s32);
            }
            if (spec.argument_options == 2) {
                value = (s16)value;
            }
            if (spec.argument_options == 1) {
                value = (s8)value;
            }
            if (spec.argument_options == 4 || spec.argument_options == 6) {
                out = func_0211bb7c(ll_val, buffer + 512, spec);
                if (out == 0) {
                    goto convert_default;
                }
            } else {
                out = func_0211b930(value, buffer + 512, spec);
                if (out == 0) {
                    goto convert_default;
                }
            }
            len = (buffer + 511) - out;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (spec.argument_options == 3) {
                value = va_arg(argList, unsigned long);
            } else if (spec.argument_options == 4) {
                ll_val = va_arg(argList, u64);
            } else if (spec.argument_options == 6) {
                ll_val = va_arg(argList, s64);
            } else if (spec.argument_options == 7) {
                value = va_arg(argList, unsigned long);
            } else if (spec.argument_options == 8) {
                value = va_arg(argList, long);
            } else {
                value = va_arg(argList, u32);
            }
            if (spec.argument_options == 2) {
                value = (u16)value;
            }
            if (spec.argument_options == 1) {
                value = (u8)value;
            }
            if (spec.argument_options == 4 || spec.argument_options == 6) {
                out = func_0211bb7c(ll_val, buffer + 512, spec);
                if (out == 0) {
                    goto convert_default;
                }
            } else {
                out = func_0211b930(value, buffer + 512, spec);
                if (out == 0) {
                    goto convert_default;
                }
            }
            len = (buffer + 511) - out;
            break;
        case 'e':
        case 'E':
        case 'f':
        case 'F':
        case 'g':
        case 'G':
            if (spec.argument_options == 9) {
                dval = va_arg(argList, long double);
            } else {
                dval = va_arg(argList, f64);
            }
            out = func_0211c478(dval, buffer + 512, spec);
            if (out == 0) {
                goto convert_default;
            }
            len = (buffer + 511) - out;
            break;
        case 'a':
        case 'A':
            if (spec.argument_options == 9) {
                dval = va_arg(argList, long double);
            } else {
                dval = va_arg(argList, f64);
            }
            out = func_0211be78(dval, buffer + 512, spec);
            if (out == 0) {
                goto convert_default;
            }
            len = (buffer + 511) - out;
            break;
        case 's':
            if (spec.argument_options == 5) {
                char *warg = va_arg(argList, char *);
                if (warg == 0) {
                    warg = (char *)&data_021506a0;
                }
                if (func_0211b1ec(buffer, warg, 512) < 0) {
                    goto convert_default;
                }
                out = buffer;
            } else {
                out = va_arg(argList, char *);
                if (out == 0) {
                    out = (char *)&data_021506a4;
                }
            }
            if (spec.alternate_form != 0) {
                len = *(u8 *)out++;
                if (spec.precision_specified != 0) {
                    if (len > spec.precision) {
                        len = spec.precision;
                    }
                }
            } else if (spec.precision_specified != 0) {
                s8 *found;
                len = spec.precision;
                found = msl_memchr(out, 0, len);
                if (found != 0) {
                    len = found - out;
                }
            } else {
                len = msl_strlen(out);
            }
            break;
        case 'n':
            p = va_arg(argList, char *);
            switch (spec.argument_options) {
            case 0:
                *(s32 *)p = total;
                break;
            case 2:
                *(s16 *)p = total;
                break;
            case 3:
                *(s32 *)p = total;
                break;
            case 6:
                *(s64 *)p = total;
                break;
            case 7:
                *(s32 *)p = total;
                break;
            case 8:
                *(s32 *)p = total;
                break;
            case 4:
                *(s64 *)p = total;
                break;
            }
            continue;
        case 'c':
            buffer[0] = va_arg(argList, s32);
            out = buffer;
            len = 1;
            break;
        case '%':
            buffer[0] = '%';
            out = buffer;
            len = 1;
            break;
        case 'p':
        case 255:
        default:
        convert_default:
            len = msl_strlen(end);
            if (len != 0) {
                if (write(context, end, len) == 0) {
                    return -1;
                }
            }
            return total + len;
        }
        count = len;
        if (spec.justification_options != 0) {
            pad = (spec.justification_options == 2) ? '0' : ' ';
            if ((*out == '+' || *out == '-' || *out == ' ') && pad == '0') {
                if (write(context, out, 1) == 0) {
                    return -1;
                }
                out += 1;
                len -= 1;
            }
            while (count < spec.field_width) {
                if (write(context, &pad, 1) == 0) {
                    return -1;
                }
                count += 1;
            }
        }
        if (len != 0) {
            if (write(context, out, len) == 0) {
                return -1;
            }
        }
        if (spec.justification_options == 0) {
            while (count < spec.field_width) {
                blank = ' ';
                if (write(context, &blank, 1) == 0) {
                    return -1;
                }
                count += 1;
            }
        }
        total += count;
    }
    return total;
}

