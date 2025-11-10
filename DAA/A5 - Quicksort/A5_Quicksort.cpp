#include <iostream>
#include <cstdlib>
using namespace std;

int compDet = 0, swapDet = 0;
int compRand = 0, swapRand = 0;

// ---------- Deterministic Partition (First Element as Pivot) ----------
int partitionDet(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low, j = high;

    while (i < j) {
        // Move j left while elements > pivot
        while (i <= high && arr[j] > pivot) {
            compDet++;
            j--;
        }
        compDet++;

        // Move i right while elements <= pivot
        while (i <= high && arr[i] <= pivot) {
            compDet++;
            i++;
        }

        if (i < j) {
            swap(arr[i], arr[j]);
            swapDet++;
        }
    }

    // Place pivot at correct position
    swap(arr[low], arr[j]);
    swapDet++;

    return j;
}

void quickSortDet(int arr[], int low, int high) {
    if (low < high) {
        int pi = partitionDet(arr, low, high);
        quickSortDet(arr, low, pi - 1);
        quickSortDet(arr, pi + 1, high);
    }
}

// ---------- Randomized Partition (First Element as Pivot) ----------
int partitionRand(int arr[], int low, int high) {
    int randomIndex = low + rand() % (high - low + 1);
    swap(arr[low], arr[randomIndex]); // random pivot at first index
    swapRand++;

    int pivot = arr[low];
    int i = low, j = high;

    while (i < j) {
        while (i <= high && arr[j] > pivot) {
            compRand++;
            j--;
        }
        compRand++;

        while (i <= high && arr[i] <= pivot) {
            compRand++;
            i++;
        }

        if (i < j) {
            swap(arr[i], arr[j]);
            swapRand++;
        }
    }

    swap(arr[low], arr[j]);
    swapRand++;

    return j;
}

void quickSortRand(int arr[], int low, int high) {
    if (low < high) {
        int pi = partitionRand(arr, low, high);
        quickSortRand(arr, low, pi - 1);
        quickSortRand(arr, pi + 1, high);
    }
}

// ---------- Main Function ----------
int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr1[50], arr2[50];
    cout << "Enter array elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr1[i];
        arr2[i] = arr1[i];
    }

    quickSortDet(arr1, 0, n - 1);
    quickSortRand(arr2, 0, n - 1);

    cout << "\nSorted Array (Deterministic Quick Sort): ";
    for (int i = 0; i < n; i++) cout << arr1[i] << " ";
    cout << "\nComparisons: " << compDet << "  Swaps: " << swapDet << endl;

    cout << "\nSorted Array (Randomized Quick Sort): ";
    for (int i = 0; i < n; i++) cout << arr2[i] << " ";
    cout << "\nComparisons: " << compRand << "  Swaps: " << swapRand << endl;

    return 0;
}
