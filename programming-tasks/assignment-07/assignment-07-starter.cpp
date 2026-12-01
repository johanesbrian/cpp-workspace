// Assignment 7 — Sorting Test Bench (starter code)
//
// Name : Johanes Baptista Timur Indra Febbriano
// NIM  : 26/580272/PA/24299
// Class: Programming IUP2
//
// ALREADY provided : test-data generator, result checker, CSV writer.
// YOU must fill in : (1) the five sorting algorithms, copied from Chapters
//                    11-12 with counters added; (2) countInversions;
//                    (3) the two search algorithms from Chapter 13 with the
//                    `steps` counter added; (4) your own nimArray and SEED.
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <algorithm>
using namespace std;

// ===================== YOUR PERSONAL DATA (must change) =================
// NIM array: the 6 middle digits of your NIM, then its last 2 digits.
// Example NIM 23/518274/TK/57081  ->  {5, 1, 8, 2, 7, 4, 8, 1}
vector<int> nimArray = {5, 8, 0, 2, 7, 2, 9, 9};
// Seed: the last 5 digits of your NIM. Example NIM above -> 57081
const unsigned int SEED = 24299;

// =========================== GLOBAL COUNTERS ============================
long long comparisons = 0;  // +1 every time two data VALUES are compared
long long writes = 0;       // +1 every time an element arr[...] is overwritten
int depth = 0;              // current recursion depth
int maxDepth = 0;           // deepest recursion reached during one sort
long long steps = 0;        // searching: +1 every time ONE array element is examined

void resetCounters() {
    comparisons = 0;
    writes = 0;
    depth = 0;
    maxDepth = 0;
    steps = 0;
}

// ===================== THE FIVE ALGORITHMS (fill in!) ===================
// Copy the implementations from the book (Chapters 11 and 12) WITHOUT
// changing their logic. The only difference: the array is passed as
// vector<int>& and n = arr.size(). Then add counters as defined in the brief.

void bubbleSort(vector<int> &arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;                      // arr[j] > arr[j + 1]
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                writes++;
                arr[j + 1] = temp;
                writes++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<int> &arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int idxMin = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;                      // arr[j] < arr[idxMin]
            if (arr[j] < arr[idxMin]) {
                idxMin = j;
            }
        }
        int temp = arr[idxMin];
        arr[idxMin] = arr[i];
        writes++;
        arr[i] = temp;
        writes++;                               // also counted when idxMin == i
    }
}

void insertionSort(vector<int> &arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            comparisons++;                      // arr[j] > key was true
            arr[j + 1] = arr[j];
            writes++;
            j--;
        }
        if (j >= 0) {
            comparisons++;                      // arr[j] > key was evaluated and false
        }                                       // (if j < 0 it was never evaluated)
        arr[j + 1] = key;
        writes++;
    }
}

void merge(vector<int> &arr, int left, int mid, int right) {
    int n1 = mid - left + 1, n2 = right - mid;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];       // copies: not counted
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        comparisons++;                          // L[i] <= R[j]
        if (L[i] <= R[j]) { arr[k] = L[i]; i++; }
        else { arr[k] = R[j]; j++; }
        writes++;
        k++;
    }
    while (i < n1) { arr[k] = L[i]; writes++; i++; k++; }   // left remainder
    while (j < n2) { arr[k] = R[j]; writes++; j++; k++; }   // right remainder
}

void mergesort(vector<int> &arr, int left, int right) {
    depth++;
    if (depth > maxDepth) {
        maxDepth = depth;
    }
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergesort(arr, left, mid);
        mergesort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
    depth--;
}

void swapCounted(int &a, int &b) {              // the book's swap(), plus 2 writes
    int temp = a;
    a = b;
    b = temp;
    writes += 2;
}

int partition(vector<int> &arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        comparisons++;                          // arr[j] < pivot
        if (arr[j] < pivot) {
            i++;
            swapCounted(arr[i], arr[j]);
        }
    }
    swapCounted(arr[i + 1], arr[high]);
    return i + 1;
}

void quicksort(vector<int> &arr, int low, int high) {
    depth++;
    if (depth > maxDepth) {
        maxDepth = depth;
    }
    if (low < high) {
        int pivotIndex = partition(arr, low, high);
        quicksort(arr, low, pivotIndex - 1);
        quicksort(arr, pivotIndex + 1, high);
    }
    depth--;
}

// ======================= ANALYSIS FUNCTION (fill in!) ===================
// Number of pairs (i, j) with i < j but data[i] > data[j].
long long countInversions(const vector<int> &data) {
    int n = data.size();
    long long count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (data[i] > data[j]) {
                count++;
            }
        }
    }
    return count;
}

// ================== TWO SEARCH ALGORITHMS (fill in!) ====================
// Copy linearSearch and binarySearch from Chapter 13 without changing their
// logic. Add `steps++` every time one element (arr[i] or arr[mid]) is
// examined — once per element, however many comparisons are made on it.
// Both return the index where target was found, or -1 if it is absent.

int linearSearch(const vector<int> &arr, int target) {
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        steps++;                                // arr[i] examined
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const vector<int> &arr, int target) {
    int n = arr.size();
    int left = 0;
    int right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        steps++;                                // arr[mid] examined (once)
        if (arr[mid] == target)
            return mid;
        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// ================= NOTHING BELOW THIS LINE NEEDS CHANGING ===============
const int NUM_ALGOS = 5;
const string ALGO_NAME[NUM_ALGOS] = {"bubble", "selection", "insertion", "merge", "quick"};

void runAlgorithm(int algo, vector<int> &arr) {
    int n = arr.size();
    switch (algo) {
        case 0: bubbleSort(arr); break;
        case 1: selectionSort(arr); break;
        case 2: insertionSort(arr); break;
        case 3: mergesort(arr, 0, n - 1); break;
        case 4: quicksort(arr, 0, n - 1); break;
    }
}

// Produces exactly the same test data on every run with the same SEED.
vector<int> makeData(const string &pattern, int n) {
    mt19937 gen(SEED + n);
    vector<int> data(n);
    if (pattern == "duplicates") {
        for (int i = 0; i < n; i++) {
            data[i] = gen() % 10;  // only 10 distinct values: 0..9
        }
        return data;
    }
    for (int i = 0; i < n; i++) {
        data[i] = gen() % 1000000;
    }
    if (pattern == "random") {
        return data;
    }
    std::sort(data.begin(), data.end());  // std::sort ONLY to build test data
    if (pattern == "reversed") {
        reverse(data.begin(), data.end());
    } else if (pattern == "nearly") {
        for (int k = 0; k < n / 20; k++) {  // scramble 5% of positions
            int a = gen() % n;
            int b = gen() % n;
            std::swap(data[a], data[b]);
        }
    }
    return data;
}

bool isSorted(const vector<int> &arr, const vector<int> &original) {
    vector<int> reference = original;
    std::sort(reference.begin(), reference.end());  // reference oracle
    return arr == reference;
}

int main() {
    // ---- Part 1: calibration on the NIM array (match your hand count)
    cout << "=== Calibration: NIM array ===" << endl;
    cout << "Inversions: " << countInversions(nimArray) << endl;
    for (int a = 0; a < NUM_ALGOS; a++) {
        vector<int> copy = nimArray;
        resetCounters();
        runAlgorithm(a, copy);
        cout << ALGO_NAME[a] << ": comparisons=" << comparisons
             << " writes=" << writes
             << " maxDepth=" << maxDepth
             << (isSorted(copy, nimArray) ? "" : "  <-- NOT SORTED!") << endl;
    }

    // Search calibration: the first NIM digit (present) and the smallest
    // digit that does not appear in the NIM array (absent).
    vector<int> sortedNim = nimArray;
    std::sort(sortedNim.begin(), sortedNim.end());
    int targets[2] = {nimArray[0], 0};
    while (std::binary_search(sortedNim.begin(), sortedNim.end(), targets[1])) {
        targets[1]++;
    }
    for (int t = 0; t < 2; t++) {
        resetCounters();
        int idxLinear = linearSearch(nimArray, targets[t]);
        long long linearSteps = steps;
        resetCounters();
        int idxBinary = binarySearch(sortedNim, targets[t]);
        cout << "search " << targets[t] << (t == 0 ? " (present)" : " (absent)")
             << ": linear steps=" << linearSteps << " index=" << idxLinear
             << " | binary steps=" << steps << " index=" << idxBinary << endl;
    }

    // ---- Part 2: operation-count experiment -> results.csv
    const int NUM_PATTERNS = 5;
    const string PATTERN[NUM_PATTERNS] = {"random", "sorted", "reversed", "nearly", "duplicates"};
    const int NUM_SIZES = 5;
    const int SIZE[NUM_SIZES] = {250, 500, 1000, 2000, 4000};

    ofstream results("results.csv");
    results << "algorithm,pattern,n,comparisons,writes,max_depth,inversions" << endl;
    for (int p = 0; p < NUM_PATTERNS; p++) {
        for (int k = 0; k < NUM_SIZES; k++) {
            vector<int> data = makeData(PATTERN[p], SIZE[k]);
            long long inversions = countInversions(data);
            for (int a = 0; a < NUM_ALGOS; a++) {
                vector<int> copy = data;
                resetCounters();
                runAlgorithm(a, copy);
                if (!isSorted(copy, data)) {
                    cout << "WARNING: " << ALGO_NAME[a] << " failed on pattern "
                         << PATTERN[p] << " n=" << SIZE[k] << endl;
                }
                results << ALGO_NAME[a] << "," << PATTERN[p] << "," << SIZE[k] << ","
                        << comparisons << "," << writes << ","
                        << maxDepth << "," << inversions << endl;
            }
        }
    }
    results.close();
    cout << "results.csv written." << endl;

    // ---- Part 3: timing experiment (random data) -> timing.csv
    const int NUM_TSIZES = 5;
    const int TSIZE[NUM_TSIZES] = {2000, 4000, 8000, 16000, 32000};
    ofstream timing("timing.csv");
    timing << "algorithm,n,time_microseconds" << endl;
    for (int k = 0; k < NUM_TSIZES; k++) {
        vector<int> data = makeData("random", TSIZE[k]);
        for (int a = 0; a < NUM_ALGOS; a++) {
            long long best = -1;
            for (int rep = 0; rep < 3; rep++) {  // keep the fastest of 3 runs
                vector<int> copy = data;
                resetCounters();
                auto start = chrono::steady_clock::now();
                runAlgorithm(a, copy);
                auto stop = chrono::steady_clock::now();
                long long us = chrono::duration_cast<chrono::microseconds>(stop - start).count();
                if (best < 0 || us < best) {
                    best = us;
                }
            }
            timing << ALGO_NAME[a] << "," << TSIZE[k] << "," << best << endl;
        }
        cout << "timing n=" << TSIZE[k] << " done." << endl;
    }
    timing.close();
    cout << "timing.csv written." << endl;

    // ---- Part 4: searching experiment (random data) -> search.csv
    // For every n: search for each of the n values that ARE in the data
    // (hits), and for n values that are NOT (misses). Linear search runs on
    // the unsorted data; binary search runs on a sorted copy.
    ofstream searchFile("search.csv");
    searchFile << "n,linear_hit_avg,linear_miss_avg,binary_hit_avg,binary_miss_avg,binary_max" << endl;
    searchFile << fixed << setprecision(2);
    for (int k = 0; k < NUM_SIZES; k++) {
        int n = SIZE[k];
        vector<int> data = makeData("random", n);
        vector<int> sortedData = data;
        std::sort(sortedData.begin(), sortedData.end());
        long long linearHit = 0, binaryHit = 0, linearMiss = 0, binaryMiss = 0, binaryMax = 0;
        bool ok = true;

        for (int i = 0; i < n; i++) {
            int target = data[i];
            resetCounters();
            int r = linearSearch(data, target);
            linearHit += steps;
            if (r < 0 || data[r] != target) ok = false;
            resetCounters();
            r = binarySearch(sortedData, target);
            binaryHit += steps;
            if (steps > binaryMax) binaryMax = steps;
            if (r < 0 || sortedData[r] != target) ok = false;
        }

        mt19937 gen(SEED * 7 + n);
        for (int q = 0; q < n; q++) {
            int target;
            do {
                target = gen() % 1000000;
            } while (std::binary_search(sortedData.begin(), sortedData.end(), target));
            resetCounters();
            if (linearSearch(data, target) != -1) ok = false;
            linearMiss += steps;
            resetCounters();
            if (binarySearch(sortedData, target) != -1) ok = false;
            binaryMiss += steps;
            if (steps > binaryMax) binaryMax = steps;
        }

        if (!ok) {
            cout << "WARNING: a search algorithm returned a wrong index at n=" << n << endl;
        }
        searchFile << n << "," << 1.0 * linearHit / n << "," << 1.0 * linearMiss / n << ","
                   << 1.0 * binaryHit / n << "," << 1.0 * binaryMiss / n << "," << binaryMax << endl;
    }
    searchFile.close();
    cout << "search.csv written." << endl;
    return 0;
}