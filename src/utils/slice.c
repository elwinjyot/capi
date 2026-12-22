#include "slice.h"
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>  
#include <stdint.h>

/*
 * This function accepts a Slice and string literal
 * and compares both case-insensitively
 *
 * Returns a boolean
 * */
bool slice_is_eqnocase(const Slice s, const char *literal) {
    const size_t lit_len = strlen(literal);
    if (lit_len > s.length) return false;
    for (size_t i = 0; i < lit_len; i++) {
        if (tolower(s.str[i]) != tolower(literal[i])) {
            return false;
        }
    }

    return true;
}

/*
 * This function accepts a Slice and converts it to a size_t
 * return a boolean to state success or error 
 * */
bool slice_to_int(const Slice s, size_t *out) {
    if (s.length == 0) return false;

    size_t n = 0;
    for (size_t i = 0; i < s.length; i++) {
        const char c = s.str[i];
        if (c < '0' || c > '9') return false;
        const size_t digit = c - '0';

        if (n > (SIZE_MAX - digit) / 10) return false;
        n = n * 10 + digit;
    }

    *out = n;
    return true;
}

/**
 * Splits `s` on `sep` into `out`. Fills at most `max` slices.
 * Returns how many were written.
 */
size_t slice_split(Slice s, char sep, Slice *out, size_t max) {
    size_t count = 0;
    char *start = s.str, *end = s.str + s.length;

    while (start < end && count < max) {
        char *next = memchr(start, sep, end - start);
        if (next == NULL)
            next = end;

        if (next > start) {
            out[count++] = (Slice){start, next - start};
        }

        start = next + 1;
    }

    return count;
}

/**
 * This method accepts a @typedef Slice and a string literal. Compares the two in memory and returns its equality
 * @param s original slice
 * @param cstr string to compare with
 * @return true if s == cstr otherwise false
 */
bool slice_eq_cstr(const Slice s, const char *cstr) {
    const size_t cstr_n = strlen(cstr);
    return s.length == cstr_n && memcmp(s.str, cstr, cstr_n) == 0;
}