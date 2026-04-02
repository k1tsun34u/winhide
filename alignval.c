#include "alignval.h"

uint32_t align_up_u32(uint32_t value, uint32_t alignment) {
	const uint32_t remainder = value % alignment;
	if (!remainder) return value;
	return value - remainder + alignment;
}

uint32_t align_down_u32(uint32_t value, uint32_t alignment) {
	return value - (value % alignment);
}

uint64_t align_up_u64(uint64_t value, uint64_t alignment) {
	const uint64_t remainder = value % alignment;
	if (!remainder) return value;
	return value - remainder + alignment;
}

uint64_t align_down_u64(uint64_t value, uint64_t alignment) {
	return value - (value % alignment);
}

size_t align_up(size_t value, size_t alignment) {
	const size_t remainder = value % alignment;
	if (!remainder) return value;
	return value - remainder + alignment;
}

size_t align_down(size_t value, size_t alignment) {
	return value - (value % alignment);
}