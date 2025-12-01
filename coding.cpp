#include <iostream>
#include <vector>
using namespace std;

// --------------------- MERGE SORT ---------------------

void mergeArrays(vector<int> &arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int i = 0; i < n2; i++)
        R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;

    // Merge the two sorted halves
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    // Copy remaining elements
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int> &arr, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        mergeArrays(arr, left, mid, right);
    }
}

// --------------------- BINARY SEARCH ---------------------

int binarySearch(const vector<int> &arr, int target) {
    int left = 0, right = arr.size() - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;  // Not found
}

// --------------------- MAIN PROGRAM ---------------------

int main() {
    vector<int> deliveryPoints = {45, 12, 89, 33, 7, 60, 17, 95, 42, 28};

    cout << "Original Delivery Points:\n";
    for (int x : deliveryPoints) cout << x << " ";
    cout << "\n\n";

    mergeSort(deliveryPoints, 0, deliveryPoints.size() - 1);

    cout << "Sorted Delivery Points:\n";
    for (int x : deliveryPoints) cout << x << " ";
    cout << "\n\n";

    int target;
    cout << "Enter delivery point to search: ";
    cin >> target;

    int index = binarySearch(deliveryPoints, target);

    if (index != -1)
        cout << "Delivery point " << target << " found at index " << index << endl;
    else
        cout << "Delivery point NOT found!" << endl;

    return 0;
}
