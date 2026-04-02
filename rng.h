#pragma once
#ifndef RNG_H
#define RNG_H

#include <stdint.h>

void rng_seed64(uint64_t value);
uint64_t rng_xorshift64(void);
int64_t rng_randint64(int64_t start, int64_t end);

#endif