#ifndef SLICE_H
#define SLICE_H

#include <stdbool.h>
#include <stddef.h>

// A representation of a slice of string from a char * buffer
typedef struct {
  char *str;
  size_t length;
} Slice;

/**
 * Compares a @ref Slice against a string literal case-insensitively.
 *
 * @param[in] s The @ref Slice to compare
 * @param[in] literal NUL-terminated string to compare against
 * @return true if literal matches the first strlen(literal) bytes of s, otherwise false
 *
 * @note Only compares the length of literal; if s is longer than literal, the
 * extra trailing bytes in s are not checked and the comparison still succeeds
 * */
bool slice_is_eqnocase(Slice s, const char *literal);

/**
 * Parses a @ref Slice of decimal digits into a size_t.
 *
 * @param[in] s The @ref Slice to parse
 * @param[out] out Set to the parsed value on success; left unmodified on failure
 * @return true on success, false if s is empty, contains a non-digit character,
 * or the value would overflow size_t
 * */
bool slice_to_int(Slice s, size_t *out);

/**
 * Compares a @ref Slice against a string literal for exact equality (case-sensitive).
 *
 * @param[in] s The @ref Slice to compare
 * @param[in] cstr NUL-terminated string to compare against
 * @return true if s and cstr have equal length and identical bytes, otherwise false
 * */
bool slice_eq_cstr(Slice s, const char *cstr);

/**
 * Splits a @ref Slice on a separator byte into at most max sub-slices.
 *
 * @param[in] s The @ref Slice to split
 * @param[in] sep The separator byte to split on
 * @param[out] out Array of at least max @ref Slice entries to write the results into
 * @param[in] max The maximum number of slices to write into out
 * @return The number of slices written to out
 *
 * @note Empty tokens (consecutive separators, or a leading/trailing separator)
 * are skipped rather than producing zero-length slices
 * @note The returned slices point into s and are only valid for its lifetime
 * */
size_t slice_split(Slice s, char sep, Slice *out, size_t max);

#endif
