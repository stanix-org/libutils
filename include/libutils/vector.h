#ifndef LIBUTILS_VECTOR_H
#define LIBUTILS_VECTOR_H

#include <stdlib.h>
#include <string.h>
#include "macro.h"

typedef struct utils_vector {
	size_t count;
	size_t capacity;
	size_t element_size;
	void *data;
} utils_vector_t;

static inline void utils_vector_init(utils_vector_t *vector, size_t element_size) {
	vector->data     = NULL;
	vector->capacity = 0;
	vector->count    = 0;
	vector->element_size = element_size;
}

static inline void utils_vector_destroy(utils_vector_t *vector) {
	free(vector->data);
	vector->data  = NULL;
	vector->count = 0;
}

static inline void *utils_vector_at(utils_vector_t *vector, size_t index) {
	return (index < vector->count) ? (char *)vector->data + index * vector->element_size : NULL;
}

static inline void *utils_vector_push_back(utils_vector_t *vector, const void *element) {
	if (vector->count == vector->capacity) {
		if (vector->capacity == 0) {
			vector->capacity = 1;
		} else {
			vector->capacity *= 2;
		}
		void *new_data = realloc(vector->data, vector->capacity * vector->element_size);
		if (!new_data) return NULL;
		vector->data = new_data;
	}

	void *ptr = (char *)vector->data + ((vector->count++) * vector->element_size);
	memcpy(ptr, element, vector->element_size);
	return ptr;
}

static inline int utils_vector_pop_back(utils_vector_t *vector, void *element) {
	if (vector->count == 0) return -1;

	void *ptr = (char *)vector->data + ((--vector->count) * vector->element_size);
	if (element) memcpy(element, ptr, vector->element_size);
	return 0;
}

static inline void utils_vector_clear(utils_vector_t *vector) {
	// NOTE : we do not actually free the vector just set it's count back to 0
	// this make it suitable for hot path loops where the same vector can be reused again and again
	vector->count = 0;
}

#define utils_vector_typed_indexed_foreach(type, element, index, vector) \
	utils_loop_var_value(size_t, index, 0) \
	for (type *element = (vector)->data; \
		index < (vector)->count; \
		element = (type *)((char *)element + (vector)->element_size), index++)

#define utils_vector_indexed_foreach(element, index, vector) utils_vector_typed_indexed_foreach (void, element, index, vector)

#define utils_vector_typed_foreach(type, element, vector) utils_vector_typed_indexed_foreach (type, element, _utils_index, vector)

#define utils_vector_foreach(element, vector) utils_vector_typed_foreach (void, element, vector)

#endif
