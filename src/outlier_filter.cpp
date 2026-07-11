#include "outlier_filter.h"
#include <stdlib.h>
#include <math.h>

int compareUint16(const void* a, const void* b) {
  return (*(uint16_t*)a - *(uint16_t*)b);
}

// Fast clustering-based outlier removal using distance from median.
// Uses MAD (Median Absolute Deviation) — robust against outliers on ESP32.
void removeOutliersUsingClustering(uint16_t* readings, uint8_t count, uint16_t& result) {
  if (count == 0) return;

  qsort(readings, count, sizeof(uint16_t), compareUint16);

  uint16_t median = (count % 2 == 0)
    ? (readings[count / 2 - 1] + readings[count / 2]) / 2
    : readings[count / 2];

  uint16_t deviations[30];
  for (uint8_t i = 0; i < count; i++) {
    deviations[i] = (readings[i] > median) ? (readings[i] - median) : (median - readings[i]);
  }
  qsort(deviations, count, sizeof(uint16_t), compareUint16);

  uint16_t mad = (count % 2 == 0)
    ? (deviations[count / 2 - 1] + deviations[count / 2]) / 2
    : deviations[count / 2];

  if (mad < 5) mad = 5;

  uint16_t threshold = mad * 2.5;
  uint32_t sumSquares = 0;
  uint8_t clusterCount = 0;

  for (uint8_t i = 0; i < count; i++) {
    uint16_t deviation = (readings[i] > median) ? (readings[i] - median) : (median - readings[i]);
    if (deviation <= threshold) {
      uint32_t v = readings[i];
      sumSquares += v * v;
      clusterCount++;
    }
  }

  result = (clusterCount > 0)
    ? (uint16_t)sqrtf((float)sumSquares / clusterCount)
    : median;
}

// Simple 3-means clustering for outlier detection.
// Iteration-based approach optimized for ESP32.
void removeOutliersUsing3Means(uint16_t* readings, uint8_t count, uint16_t& result) {
  if (count < 4) {
    uint32_t sum = 0;
    for (uint8_t i = 0; i < count; i++) sum += readings[i];
    result = sum / count;
    return;
  }

  qsort(readings, count, sizeof(uint16_t), compareUint16);

  uint16_t c1 = readings[count / 4];
  uint16_t c2 = readings[count / 2];
  uint16_t c3 = readings[(3 * count) / 4];

  // Data has no spread — fall back to MAD clustering
  if ((c3 - c1) < 20) {
    removeOutliersUsingClustering(readings, count, result);
    return;
  }

  // K-means: 3 iterations (fast enough for ESP32)
  for (uint8_t iter = 0; iter < 3; iter++) {
    uint32_t sum1 = 0, sum2 = 0, sum3 = 0;
    uint8_t count1 = 0, count2 = 0, count3 = 0;

    for (uint8_t i = 0; i < count; i++) {
      uint16_t dist1 = (readings[i] > c1) ? (readings[i] - c1) : (c1 - readings[i]);
      uint16_t dist2 = (readings[i] > c2) ? (readings[i] - c2) : (c2 - readings[i]);
      uint16_t dist3 = (readings[i] > c3) ? (readings[i] - c3) : (c3 - readings[i]);
      if      (dist1 <= dist2 && dist1 <= dist3) { sum1 += readings[i]; count1++; }
      else if (dist2 <= dist3)                   { sum2 += readings[i]; count2++; }
      else                                        { sum3 += readings[i]; count3++; }
    }

    if (count1 > 0) c1 = sum1 / count1;
    if (count2 > 0) c2 = sum2 / count2;
    if (count3 > 0) c3 = sum3 / count3;
  }

  // Final assignment — pick the largest cluster's RMS
  uint32_t sumSq1 = 0, sumSq2 = 0, sumSq3 = 0;
  uint8_t count1 = 0, count2 = 0, count3 = 0;

  for (uint8_t i = 0; i < count; i++) {
    uint16_t dist1 = (readings[i] > c1) ? (readings[i] - c1) : (c1 - readings[i]);
    uint16_t dist2 = (readings[i] > c2) ? (readings[i] - c2) : (c2 - readings[i]);
    uint16_t dist3 = (readings[i] > c3) ? (readings[i] - c3) : (c3 - readings[i]);
    if      (dist1 <= dist2 && dist1 <= dist3) { uint32_t v = readings[i]; sumSq1 += v * v; count1++; }
    else if (dist2 <= dist3)                   { uint32_t v = readings[i]; sumSq2 += v * v; count2++; }
    else                                        { uint32_t v = readings[i]; sumSq3 += v * v; count3++; }
  }

  uint8_t  maxCount = count1;
  uint32_t maxSumSq = sumSq1;
  if (count2 > maxCount) { maxCount = count2; maxSumSq = sumSq2; }
  if (count3 > maxCount) { maxCount = count3; maxSumSq = sumSq3; }

  result = (maxCount > 0)
    ? (uint16_t)sqrtf((float)maxSumSq / maxCount)
    : readings[count / 2];
}
