#include "dyna.h"

/**
* @result if the array is allocated invalidly,
* then DYNA_INVALID_SIZE, otherwise - the number of elements
* in the array
*/
size_t dyna_size(const void* dyna_mem) {
	if (!dyna_mem) return DYNA_INVALID_SIZE;

	dyna_header_t* hdr = DYNA_HDR_FROM_DATA(dyna_mem);
	if (hdr->magic != DYNA_HDR_MAGIC) return DYNA_INVALID_SIZE;
	return hdr->num_units;
}

/**
* @result if the array is allocated invalidly,
* then DYNA_INVALID_SIZE, otherwise - the capacity of the array
*/
size_t dyna_capacity(const void* dyna_mem) {
	if (!dyna_mem) return DYNA_INVALID_SIZE;

	dyna_header_t* hdr = DYNA_HDR_FROM_DATA(dyna_mem);
	if (hdr->magic != DYNA_HDR_MAGIC) return DYNA_INVALID_SIZE;
	return hdr->capacity;
}

void* dyna_alloc(size_t unit_size, size_t num_units) {
	const size_t capacity = align_up(num_units, DYNA_BASIC_CAPACITY);
	const size_t data_size = unit_size * capacity;
	const size_t total_size = sizeof(dyna_header_t) + data_size;

	dyna_header_t* hdr = (dyna_header_t*)malloc(total_size);
	if (!hdr) return NULL;

	hdr->magic = DYNA_HDR_MAGIC;
	hdr->unit_size = unit_size;
	hdr->num_units = 0;
	hdr->capacity = capacity;
	return DYNA_DATA_FROM_HDR(hdr);
}

void dyna_free(void* dyna_mem) {
	if (!dyna_mem) return;

	dyna_header_t* hdr = DYNA_HDR_FROM_DATA(dyna_mem);
	if (hdr->magic != DYNA_HDR_MAGIC) return;

	free(hdr);
}

/**
* @param dyna_mem if dyna_mem is not a validly allocated array or
* it was not possible to allocate enough memory, then it returns NULL,
* otherwise a new array
* @param num_units new number of units in array
*/
void* dyna_realloc(void* dyna_mem, size_t num_units) {
	if (!dyna_mem) return NULL;

	dyna_header_t* hdr = DYNA_HDR_FROM_DATA(dyna_mem);
	if (hdr->magic != DYNA_HDR_MAGIC || hdr->unit_size < 1) return NULL;

	size_t new_capacity = hdr->capacity;
	if (num_units < hdr->capacity / 4) new_capacity = hdr->capacity / 2;
	if (num_units > new_capacity) {
		if (!new_capacity) new_capacity = DYNA_BASIC_CAPACITY;
		while (new_capacity < num_units) {
			if (new_capacity > SIZE_MAX / 2) {
				new_capacity = num_units;
				break;
			}

			new_capacity *= 2;
		}
	}

	if (new_capacity < DYNA_BASIC_CAPACITY) new_capacity = DYNA_BASIC_CAPACITY;
	if (new_capacity < num_units) new_capacity = num_units;

	if (new_capacity == hdr->capacity) {
		hdr->num_units = num_units;
		return dyna_mem;
	}

	if (
		hdr->unit_size != 0 &&
		new_capacity > SIZE_MAX / hdr->unit_size
	) return NULL;

	const size_t data_size = new_capacity * hdr->unit_size;
	const size_t total_size = sizeof(dyna_header_t) + data_size;
	dyna_header_t* new_hdr = (dyna_header_t*)realloc(hdr, total_size);
	if (!new_hdr) return NULL;

	new_hdr->num_units = num_units;
	new_hdr->capacity = new_capacity;
	return DYNA_DATA_FROM_HDR(new_hdr);
}

/**
* @param dyna_mem if dyna_mem is not a validly allocated array or
* it was not possible to allocate enough memory, then it returns NULL,
* otherwise a new array
* @param unit element to be added to the array, must not overlap with dyna_mem
* @param pos_at position where the element will be inserted
*/
void* dyna_insert(void* dyna_mem, const void* unit, size_t pos_at) {
	if (!dyna_mem) return NULL;

	dyna_header_t* hdr = DYNA_HDR_FROM_DATA(dyna_mem);
	const size_t old_num_units = hdr->num_units;
	const size_t unit_size = hdr->unit_size;
	if (
		hdr->magic != DYNA_HDR_MAGIC ||
		unit_size < 1 ||
		pos_at > old_num_units
	) return NULL;

	void* new_mem = dyna_realloc(dyna_mem, old_num_units + 1);
	if (!new_mem) return NULL;

	const size_t to_move = (old_num_units - pos_at) * unit_size;
	char* buffer = ((char*)new_mem) + pos_at * unit_size;
	memmove(buffer + unit_size, buffer, to_move);
	memcpy(buffer, unit, unit_size);
	return new_mem;
}

/**
* @param dyna_mem if dyna_mem is not a validly allocated array or
* it was not possible to allocate enough memory, then it returns NULL,
* otherwise a new array
* @param pos_at position at which the element will be removed
*/
void* dyna_remove(void* dyna_mem, size_t pos_at) {
	if (!dyna_mem) return NULL;

	dyna_header_t* hdr = DYNA_HDR_FROM_DATA(dyna_mem);
	const size_t old_num_units = hdr->num_units;
	const size_t unit_size = hdr->unit_size;
	if (
		hdr->magic != DYNA_HDR_MAGIC ||
		unit_size < 1 ||
		pos_at >= old_num_units
	) return NULL;

	char* buffer = (char*)dyna_mem;
	char* dst = buffer + pos_at * unit_size;
	char* src = dst + unit_size;
	const size_t to_move = (old_num_units - pos_at - 1) * unit_size;
	memmove(dst, src, to_move);
	return dyna_realloc(dyna_mem, old_num_units - 1);
}

/**
* @param dyna_mem if dyna_mem is not a validly allocated array or
* it was not possible to allocate enough memory, then it returns NULL,
* otherwise a new array (not always)
* @param unit element to be added to the array, must not overlap with dyna_mem
*/
void* dyna_push_back(void* dyna_mem, const void* unit) {
	if (!dyna_mem) return NULL;

	dyna_header_t* hdr = DYNA_HDR_FROM_DATA(dyna_mem);
	if (hdr->magic != DYNA_HDR_MAGIC || hdr->unit_size < 1) return NULL;
	return dyna_insert(dyna_mem, unit, hdr->num_units);
}

/**
* @param dyna_mem if dyna_mem is not a validly allocated array or
* it was not possible to allocate enough memory, then it returns NULL,
* otherwise a new array (not always)
* @param unit element to be added to the array, must not overlap with dyna_mem
*/
void* dyna_push_front(void* dyna_mem, const void* unit) {
	return dyna_insert(dyna_mem, unit, 0);
}