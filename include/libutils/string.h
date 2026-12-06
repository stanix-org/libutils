#ifndef LIBUTILS_STRING_H
#define LIBUTILS_STRING_H

#include "vector.h"
#include <stdbool.h>

typedef struct utils_string {
	utils_vector_t vector;
} utils_string_t;

static inline bool utils_string_init(utils_string_t *string) {
	utils_vector_init(&string->vector, sizeof(char));
	char null = '\0';
	return utils_vector_push_back(&string->vector, &null) != NULL;
}

static inline bool utils_string_init_from_cstr(utils_string_t *string, const char *cstr) {
	utils_vector_init(&string->vector, sizeof(char));
	return utils_vector_push_back_multiple(&string->vector, cstr, strlen(cstr) + 1) != NULL;
}

static inline void utils_string_destroy(utils_string_t *string) {
	utils_vector_destroy(&string->vector);
}

static inline size_t utils_string_length(utils_string_t *string) {
	// do not count the null terminator
	utils_assert(string->vector.count > 0);
	return string->vector.count - 1;
}

static inline const char *utils_string_to_cstr(utils_string_t *string) {
	return string->vector.data;
}

static inline bool utils_string_append_buf(utils_string_t *string, const char *buf, size_t size) {
	char *ptr = utils_vector_grow_multiple(&string->vector, size);
	if (!ptr) return false;
	ptr--;

	memcpy(ptr, buf, size);
	ptr[size] = '\0';
	return true;
}

static inline bool utils_string_append_char(utils_string_t *string, char c) {
	return utils_string_append_buf(string, &c, sizeof(c));
}

static inline bool utils_string_append_cstr(utils_string_t *string, const char *cstr) {
	return utils_string_append_buf(string, cstr, strlen(cstr));
}

static inline bool utils_string_append_string(utils_string_t *string, utils_string_t *to_append) {
	return utils_string_append_buf(string, to_append->vector.data, utils_string_length(to_append));
}

#endif
