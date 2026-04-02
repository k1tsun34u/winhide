#pragma once
#ifndef ALIGNVAL_H
#define ALIGNVAL_H

#include <stdint.h>

uint32_t align_up_u32(uint32_t value, uint32_t alignment);
uint32_t align_down_u32(uint32_t value, uint32_t alignment);
uint64_t align_up_u64(uint64_t value, uint64_t alignment);
uint64_t align_down_u64(uint64_t value, uint64_t alignment);
size_t align_up(size_t value, size_t alignment);
size_t align_down(size_t value, size_t alignment);

#endif