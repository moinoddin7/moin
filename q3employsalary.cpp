#include <iostream>
using namespace std;

float salaries[100];  // Global array to store salaries
int n;                // Number of employees

// Function to input salaries
void inputSalaries() {
    cout << "Enter number of employees: ";
    cin >> n;

    cout << "Enter salaries of " << n << " employees:\n";
    for (int i = 0; i < n; i++) {
        cin >> salaries[i];
    }
}

// Function to display salaries
void displaySalaries() {
    cout << "Salaries: ";
    for (int i = 0; i < n; i++) {
        cout << salaries[i] << " ";
    }
    cout << endl;
}

// Selection Sort (Ascending order)
void selectionSort() {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (salaries[j] < salaries[minIndex]) {
                minIndex = j;
            }
        }
        // Swap
        float temp = salaries[i];
        salaries[i] = salaries[minIndex];
        salaries[minIndex] = temp;
    }

    cout << "\nSalaries after Selection Sort (Ascending Order):\n";
    displaySalaries();
}

// Bubble Sort (Ascending order)
void bubbleSort() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (salaries[j] > salaries[j + 1]) {
                // Swap
                float temp = salaries[j];
                salaries[j] = salaries[j + 1];
                salaries[j + 1] = temp;
            }
        }
    }

    cout << "\nSalaries after Bubble Sort (Ascending Order):\n";
    displaySalaries();
}

// Function to display top 5 highest salaries
void displayTopFive() {
    cout << "\nTop 5 highest salaries in the company:\n";

    int printed = 0;
    for (int i = n - 1; i >= 0 && printed < 5; i--) {
        cout << salaries[i] << endl;
        printed++;
    }
}
 

// Main program
int main() {
    int choice;

    inputSalaries();

    do {
        cout << "\n====== MENU ======\n";
        cout << "1. Display Salaries\n";
        cout << "2. Sort using Selection Sort\n";
        cout << "3. Sort using Bubble Sort\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displaySalaries();
                break;
            case 2:
                selectionSort();
                displayTopFive();
                break;
            case 3:
                bubbleSort();
                displayTopFive();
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
