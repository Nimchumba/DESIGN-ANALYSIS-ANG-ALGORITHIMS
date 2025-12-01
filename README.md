# DESIGN-ANALYSIS-ANG-ALGORITHIMS[merge sort.cpp](https://github.com/user-attachments/files/23865100/merge.sort.cpp)
#include <iostream>
#include <vector>
#include <chrono>
#include <random>
using namespace std;

// Merge two sorted arrays
vector<int> mergeArrays(const vector<int>& left, const vector<int>& right) {
    vector<int> merged;
    int i = 0, j = 0;

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j]) {
            merged.push_back(left[i]);
            i++;
        } else {
            merged.push_back(right[j]);
            j++;
        }
    }

    while (i < left.size()) merged.push_back(left[i++]);
    while (j < right.size()) merged.push_back(right[j++]);

    return merged;
}

// Merge Sort
vector<int> mergeSort(const vector<int>& arr) {
    if (arr.size() <= 1) return arr;

    int mid = arr.size() / 2;

    vector<int> left(arr.begin(), arr.begin() + mid);
    vector<int> right(arr.begin() + mid, arr.end());

    left = mergeSort(left);
    right = mergeSort(right);

    return mergeArrays(left, right);
}

// Binary Search
int binarySearch(const vector<int>& arr, int target) {
    int lo = 0, hi = arr.size() - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }

    return -1;
}

// Time measurement helper
template <typename Func>
long long measureTime(Func f) {
    auto start = chrono::high_resolution_clock::now();
    f();
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

int main() {
    // -------- SAMPLE (10 ITEMS) --------
    vector<int> sample10 = {73, 10, 45, 2, 39, 88, 16, 54, 67, 21};
    int target10 = 39;

    cout << "===== SAMPLE INPUT: 10 ITEMS =====\nOriginal: ";
    for (int x : sample10) cout << x << " ";
    cout << "\n";

    long long sortTime10 = measureTime([&]() { sample10 = mergeSort(sample10); });

    cout << "Sorted: ";
    for (int x : sample10) cout << x << " ";
    cout << "\n";

    long long searchTime10 = measureTime([&]() { binarySearch(sample10, target10); });

    cout << "Sort Time: " << sortTime10 << " microseconds\n";
    cout << "Search Time: " << searchTime10 << " microseconds\n\n";

    // -------- SAMPLE (1000 ITEMS) --------
    vector<int> sample1000(1000);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 10000);

    for (int &x : sample1000) x = dist(gen);

    int target1000 = 5000;
    sample1000[500] = target1000;

    cout << "===== SAMPLE INPUT: 1000 ITEMS =====\n";

    long long sortTime1000 = measureTime([&]() { sample1000 = mergeSort(sample1000); });
    long long searchTime1000 = measureTime([&]() { binarySearch(sample1000, target1000); });

    cout << "Sort Time: " << sortTime1000 << " microseconds\n";
    cout << "Search Time: " << searchTime1000 << " microseconds\n";

    return 0;
}
