#include <iostream>
using namespace std;

void printArray(int *a, int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

// Checks whether the value is already among the first count elements.
bool exists(int *a, int count, int value) {
    for (int i = 0; i < count; i++)
        if (a[i] == value) return true;
    return false;
}

// Every key must be unique, so a repeated value is rejected.
void inputArray(int *a, int n) {
    int count = 0;
    while (count < n) {
        int value;
        cout << "Element " << count + 1 << ": ";
        cin >> value;
        if (exists(a, count, value)) {
            cout << "This key already exists. Enter another value." << endl;
            continue;
        }
        a[count++] = value;
    }
}

// Bubble sort: neighbours are swapped until the largest element "floats" to the end.
// If a pass makes no swaps, the array is already sorted and the loop stops.
void bubbleSort(int *a, int n) {
    int comparisons = 0, swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            comparisons++;
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        cout << "Pass " << i + 1 << ": ";
        printArray(a, n);
        if (!swapped) break;
    }
    cout << "Comparisons: " << comparisons << ", swaps: " << swaps << endl;
}

int main() {
    int choice;
    do {
        cout << endl << "===== BUBBLE SORT =====" << endl;
        cout << "1. Sort an array" << endl;
        cout << "0. Exit" << endl;
        cout << "Your choice: ";
        cin >> choice;
        if (choice == 1) {
            int n;
            cout << "Enter N (N > 0): ";
            cin >> n;
            if (n <= 0) {
                cout << "N must be greater than 0." << endl;
                continue;
            }
            int *a = new int[n];
            inputArray(a, n);
            cout << "Original array: ";
            printArray(a, n);
            bubbleSort(a, n);
            cout << "Sorted array:   ";
            printArray(a, n);
            delete[] a;
        } else if (choice != 0) {
            cout << "Wrong choice. Try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
