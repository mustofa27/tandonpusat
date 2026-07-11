#pragma once
#include <stdint.h>

int compareUint16(const void* a, const void* b);
void removeOutliersUsingClustering(uint16_t* readings, uint8_t count, uint16_t& result);
void removeOutliersUsing3Means(uint16_t* readings, uint8_t count, uint16_t& result);
