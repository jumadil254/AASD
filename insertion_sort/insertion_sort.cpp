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

// Insertion sort: each element is moved left until it stands in its place.
void insertionSort(int *a, int n) {
    int comparisons = 0, shifts = 0;
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (a[j] <= key) break;
            a[j + 1] = a[j];
            shifts++;
            j--;
        }
        a[j + 1] = key;
        cout << "Step " << i << ": ";
        printArray(a, n);
    }
    cout << "Comparisons: " << comparisons << ", shifts: " << shifts << endl;
}

int main() {
    int choice;
    do {
        cout << endl << "===== INSERTION SORT =====" << endl;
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
            insertionSort(a, n);
            cout << "Sorted array:   ";
            printArray(a, n);
            delete[] a;
        } else if (choice != 0) {
            cout << "Wrong choice. Try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
