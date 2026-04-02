#include "rng.h"

static uint64_t RNG_STATE64 = 88172645463325252ull;

void rng_seed64(uint64_t value) {
	if (!value) value = 88172645463325252ull;
	RNG_STATE64 = value;
}

uint64_t rng_xorshift64(void) {
	uint64_t x = RNG_STATE64;
	x ^= x << 13;
	x ^= x >> 7;
	x ^= x << 17;
	return RNG_STATE64 = x;
}

int64_t rng_randint64(int64_t start, int64_t end) {
	if (start > end) {
		int64_t tmp = start;
		start = end;
		end = tmp;
	}

	uint64_t range = (uint64_t)(end - start + 1);
	return start + (int64_t)(rng_xorshift64() % range);
}