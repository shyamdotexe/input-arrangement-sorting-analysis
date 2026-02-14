#include "simple_sorts.h"
#include "../Metrics/metrics.h"
#include <algorithm>

using namespace std;

/* ===================== BUBBLE SORT ===================== */
void bubbleSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                moves += 3;   // swap = 3 moves
            }
        }
    }
}

/* ===================== SELECTION SORT ===================== */
void selectionSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;

        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }

        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
            moves += 3;
        }
    }
}

/* ===================== INSERTION SORT ===================== */
void insertionSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        moves++;                 // key copied
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                moves++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        moves++;
    }
}
