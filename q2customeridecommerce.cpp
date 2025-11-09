#include <iostream>
using namespace std;

int ids[100];   // Global array for storing customer IDs
int n;          // Number of IDs

// Function to input IDs
void inputIDs() {
    cout << "Enter number of customer IDs: ";
    cin >> n;

    cout << "Enter " << n << " customer IDs:\n";
    for (int i = 0; i < n; i++) {
        cin >> ids[i];
    }
}

// Function to display IDs
void displayIDs() {
    cout << "Customer IDs: ";
    for (int i = 0; i < n; i++) {
        cout << ids[i] << " ";
    }
    cout << endl;
}

// Function for Linear Search
void linearSearch() {
    int key;
    cout << "Enter ID to search (Linear Search): ";
    cin >> key;

    for (int i = 0; i < n; i++) {
        if (ids[i] == key) {
            cout << "Customer ID " << key << " found at position " << i + 1 << ".\n";
            return; // ✅ stop the function immediately
        }
    }

    // ✅ If loop finishes, ID was not found
    cout << "Customer ID not found.\n";
}


// Simple Bubble Sort (for Binary Search)
void bubbleSort() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (ids[j] > ids[j + 1]) {
                int temp = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = temp;
            }
        }
    }
}

// Function for Binary Search
void binarySearch() {
    // First sort the array
    bubbleSort();

    cout << "Sorted IDs: ";
    for (int i = 0; i < n; i++)
        cout << ids[i] << " ";
    cout << endl;

    int key;
    cout << "Enter ID to search (Binary Search): ";
    cin >> key;

    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (ids[mid] == key) {
            cout << "Customer ID " << key << " found at position " << mid + 1 << " in sorted list.\n";
            return;   // ✅ Found → exit the function
        }
        else if (ids[mid] < key)
            left = mid + 1;
        else
            right = mid - 1;
    }

    // ✅ If loop finishes, key was not found
    cout << "Customer ID not found in sorted list.\n";
}


// Main program
int main() {
    int choice;

    inputIDs();

    do {
        cout << "\n------ MENU ------\n";
        cout << "1. Display Customer IDs\n";
        cout << "2. Linear Search\n";
        cout << "3. Binary Search\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayIDs();
                break;
            case 2:
                linearSearch();
                break;
            case 3:
                binarySearch();
                break;
            case 4:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
