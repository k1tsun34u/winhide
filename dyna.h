#pragma once
#ifndef DYNA_H
#define DYNA_H			// DYNamic Arrays

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "alignval.h"

#define DYNA_HDR_MAGIC						0xDEADBEEF
#define DYNA_BASIC_CAPACITY					64

#define DYNA_DATA_FROM_HDR(_$dyna_hdr)		((void*)(((dyna_header_t*)_$dyna_hdr) + 1))
#define DYNA_HDR_FROM_DATA(_$dyna_data)		((void*)(((dyna_header_t*)_$dyna_data) - 1))

#define DYNA_INVALID_SIZE					((size_t)-1)

typedef struct _dyna_header_t {
	uint32_t		magic;
	size_t			unit_size;
	size_t			num_units;
	size_t			capacity;
} dyna_header_t;

size_t dyna_size(const void* dyna_mem);
size_t dyna_capacity(const void* dyna_mem);

void* dyna_alloc(size_t unit_size, size_t num_units);
void dyna_free(void* dyna_mem);
void* dyna_realloc(void* dyna_mem, size_t num_units);
void* dyna_insert(void* dyna_mem, const void* unit, size_t pos_at);
void* dyna_remove(void* dyna_mem, size_t pos_at);
void* dyna_push_back(void* dyna_mem, const void* unit);
void* dyna_push_front(void* dyna_mem, const void* unit);

#endif