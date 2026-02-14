#include "data_generator.h"
#include <cstdlib>
#include <algorithm>

using namespace std;

// Random dataset
vector<int> generateRandom(int n, int maxVal) {
    vector<int> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = rand() % maxVal;
    }
    return data;
}

// Sorted dataset
vector<int> generateSorted(int n) {
    vector<int> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = i;
    }
    return data;
}

// Reverse-sorted dataset
vector<int> generateReverseSorted(int n) {
    vector<int> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = n - i;
    }
    return data;
}

// Nearly sorted dataset
vector<int> generateNearlySorted(int n, double disorder) {
    vector<int> data = generateSorted(n);
    int swaps = static_cast<int>(n * disorder);

    for (int i = 0; i < swaps; i++) {
        int idx1 = rand() % n;
        int idx2 = rand() % n;
        swap(data[idx1], data[idx2]);
    }
    return data;
}

// Duplicate-heavy dataset
vector<int> generateDuplicateHeavy(int n, int uniqueVals) {
    vector<int> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = rand() % uniqueVals;
    }
    return data;
}

// All elements equal
vector<int> generateAllEqual(int n, int value) {
    return vector<int>(n, value);
}

// Alternating high-low pattern
vector<int> generateAlternating(int n) {
    vector<int> data(n);
    int low = 1, high = n;

    for (int i = 0; i < n; i++) {
        if (i % 2 == 0)
            data[i] = low++;
        else
            data[i] = high--;
    }
    return data;
}

// One element out of place
vector<int> generateOneOutOfPlace(int n) {
    vector<int> data = generateSorted(n);
    if (n > 1) {
        swap(data[n - 1], data[n / 2]);
    }
    return data;
}
