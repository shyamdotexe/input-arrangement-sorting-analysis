#include "advanced_sorts.h"
#include "../Metrics/metrics.h"
#include <algorithm>

using namespace std;

/* ===================== MERGE SORT ===================== */

static void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) {
        L[i] = arr[l + i];
        moves++;
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[m + 1 + j];
        moves++;
    }

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
        moves++;
    }

    while (i < n1) {
        arr[k++] = L[i++];
        moves++;
    }

    while (j < n2) {
        arr[k++] = R[j++];
        moves++;
    }
}

static void mergeSortUtil(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortUtil(arr, l, m);
        mergeSortUtil(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void mergeSort(vector<int>& arr) {
    if (!arr.empty())
        mergeSortUtil(arr, 0, arr.size() - 1);
}

/* ===================== QUICK SORT ===================== */
/* Pivot strategy: LAST ELEMENT (document this in paper) */

static int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    moves++;

    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            moves += 3;
        }
    }
    swap(arr[i + 1], arr[high]);
    moves += 3;

    return i + 1;
}

static void quickSortUtil(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortUtil(arr, low, pi - 1);
        quickSortUtil(arr, pi + 1, high);
    }
}

void quickSort(vector<int>& arr) {
    if (!arr.empty())
        quickSortUtil(arr, 0, arr.size() - 1);
}

/* ===================== HEAP SORT ===================== */

static void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        comparisons++;
        if (arr[left] > arr[largest])
            largest = left;
    }

    if (right < n) {
        comparisons++;
        if (arr[right] > arr[largest])
            largest = right;
    }

    if (largest != i) {
        swap(arr[i], arr[largest]);
        moves += 3;
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();

    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // Extract elements from heap
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        moves += 3;
        heapify(arr, i, 0);
    }
}
