#include <iostream>
#include <vector>
#include <string>
#include <chrono>

#include "../Data_Generator/data_generator.h"
#include "../Sorting_Algorithms/simple_sorts.h"
#include "../Sorting_Algorithms/advanced_sorts.h"
#include "../Metrics/metrics.h"

using namespace std;
using namespace std::chrono;

static const int RUNS = 5;   // number of repetitions per test

/* ===================== MEASUREMENT WRAPPER ===================== */
template <typename SortFunc>
void measure(const string& algoName,
             const vector<int>& original,
             SortFunc sortFunc,
             const string& dataset,
             int n)
{
    double totalTime = 0;
    long long totalComp = 0;
    long long totalMoves = 0;

    for (int i = 0; i < RUNS; i++) {
        vector<int> arr = original;

        resetMetrics();
        auto start = high_resolution_clock::now();
        sortFunc(arr);
        auto end = high_resolution_clock::now();

        double timeTaken =
            duration<double, micro>(end - start).count();

        totalTime += timeTaken;
        totalComp += comparisons;
        totalMoves += moves;
    }

    cout << algoName << ","
         << dataset << ","
         << n << ","
         << (totalTime / RUNS) << ","
         << (totalComp / RUNS) << ","
         << (totalMoves / RUNS)
         << endl;
}

/* ===================== DATASET DISPATCH ===================== */
vector<int> getDataset(const string& name, int n)
{
    if (name == "Random") return generateRandom(n);
    if (name == "Sorted") return generateSorted(n);
    if (name == "Reverse") return generateReverseSorted(n);
    if (name == "NearlySorted") return generateNearlySorted(n);
    if (name == "Duplicates") return generateDuplicateHeavy(n);
    if (name == "AllEqual") return generateAllEqual(n);
    if (name == "Alternating") return generateAlternating(n);

    return {};
}

/* ===================== RUN ALL ALGORITHMS ===================== */
void runAllAlgorithms(const vector<int>& data,
                      const string& dataset,
                      int n)
{
    measure("Bubble", data, bubbleSort, dataset, n);
    measure("Selection", data, selectionSort, dataset, n);
    measure("Insertion", data, insertionSort, dataset, n);

    measure("Merge", data, mergeSort, dataset, n);
    measure("Quick", data, quickSort, dataset, n);
    measure("Heap", data, heapSort, dataset, n);
}

/* ===================== EXPERIMENT DRIVER ===================== */
void runExperiment()
{
    vector<int> sizes = {1000, 5000, 10000};
    vector<string> datasets = {
        "Random", "Sorted", "Reverse",
        "NearlySorted", "Duplicates",
        "AllEqual", "Alternating"
    };

    // CSV header
    cout << "Algorithm,Dataset,Size,AvgTime(us),AvgComparisons,AvgMoves\n";

    for (int n : sizes) {
        for (const string& dataset : datasets) {
            vector<int> data = getDataset(dataset, n);
            runAllAlgorithms(data, dataset, n);
        }
    }
}
