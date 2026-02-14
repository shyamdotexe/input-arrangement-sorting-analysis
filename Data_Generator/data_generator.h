#ifndef DATA_GENERATOR_H
#define DATA_GENERATOR_H

#include <vector>

// Random dataset
std::vector<int> generateRandom(int n, int maxVal = 1000000);

// Sorted dataset
std::vector<int> generateSorted(int n);

// Reverse-sorted dataset
std::vector<int> generateReverseSorted(int n);

// Nearly sorted dataset
std::vector<int> generateNearlySorted(int n, double disorder = 0.05);

// Duplicate-heavy dataset
std::vector<int> generateDuplicateHeavy(int n, int uniqueVals = 5);

// All elements equal
std::vector<int> generateAllEqual(int n, int value = 42);

// Alternating high-low pattern
std::vector<int> generateAlternating(int n);

// One element out of place
std::vector<int> generateOneOutOfPlace(int n);

#endif
