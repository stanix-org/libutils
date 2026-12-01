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
	utils_assert(index < vector->count);
	return (char *)vector->data + index * vector->element_size;
}

static inline void *utils_vector_grow_multiple(utils_vector_t *vector, size_t n) {
	if (vector->count + n > vector->capacity) {
		size_t new_capacity = vector->capacity * 2 + n;
		void *new_data = realloc(vector->data, new_capacity * vector->element_size);
		if (!new_data) return NULL;
		vector->capacity = new_capacity;
		vector->data     = new_data;
	}

	void *ptr = (char *)vector->data + vector->count * vector->element_size;
	vector->count += n;
	return ptr;
}

static inline void *utils_vector_grow(utils_vector_t *vector) {
	return utils_vector_grow_multiple(vector, 1);
}

static inline void *utils_vector_push_back_multiple(utils_vector_t *vector, const void *elements, size_t n) {
	utils_assert(elements);
	void *ptr = utils_vector_grow_multiple(vector, n);
	memcpy(ptr, elements, vector->element_size * n);
	return ptr;
}

static inline void *utils_vector_push_back(utils_vector_t *vector, const void *element) {
	utils_assert(element);
	return utils_vector_push_back_multiple(vector, element, 1);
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
