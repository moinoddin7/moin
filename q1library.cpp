Q3

#include <iostream>
using namespace std;

// Global arrays
int borrowCount[100];   // Number of times each book is borrowed
int n;                  // Total number of books

// Function to input borrow counts
void inputBorrowData() {
    cout << "Enter total number of books: ";
    cin >> n;

    cout << "Enter number of times each book has been borrowed:\n";
    for (int i = 0; i < n; i++) {
        cout << "Book " << i + 1 << ": ";
        cin >> borrowCount[i];
    }
}

// Function to compute average number of borrowings
void computeAverage() {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += borrowCount[i];
    }
    float avg = (float)sum / n;
    cout << "\nAverage number of books borrowed: " << avg << endl;
    cout << "Time Complexity: O(n)\n";
    cout << "Space Complexity: O(1)\n";
}

// Function to find book with highest and lowest borrowings
void findHighLow() {
    int highest = borrowCount[0];
    int lowest = borrowCount[0];
    int highIndex = 0, lowIndex = 0;

    for (int i = 1; i < n; i++) {
        if (borrowCount[i] > highest) {
            highest = borrowCount[i];
            highIndex = i;
        }
        if (borrowCount[i] < lowest) {
            lowest = borrowCount[i];
            lowIndex = i;
        }
    }

    cout << "\nBook with Highest Borrowings: Book " << highIndex + 1 << " (" << highest << " times)\n";
    cout << "Book with Lowest Borrowings:  Book " << lowIndex + 1 << " (" << lowest << " times)\n";
    cout << "Time Complexity: O(n)\n";
    cout << "Space Complexity: O(1)\n";
}

// Function to count members (or books) with 0 borrowings
void countZeroBorrow() {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (borrowCount[i] == 0)
            count++;
    }
    cout << "\nNumber of books never borrowed: " << count << endl;
    cout << "Time Complexity: O(n)\n";
    cout << "Space Complexity: O(1)\n";
}

// Function to find mode (most frequently borrowed count)
void findMode() {
    int mode = borrowCount[0];
    int maxCount = 0;

    for (int i = 0; i < n; i++) {
        int freq = 0;
        for (int j = 0; j < n; j++) {
            if (borrowCount[j] == borrowCount[i])
                freq++;
        }
        if (freq > maxCount) {
            maxCount = freq;
            mode = borrowCount[i];
        }
    }

    cout << "\nMost frequently borrowed count (Mode): " << mode 
         << " (occurs " << maxCount << " times)\n";
    cout << "Time Complexity: O(n^2)\n";
    cout << "Space Complexity: O(1)\n";
}

// Main program
int main() {
    int choice;
    inputBorrowData();

    do {
        cout << "\n------ LIBRARY MENU ------\n";
        cout << "1. Compute Average Borrowings\n";
        cout << "2. Find Highest and Lowest Borrowings\n";
        cout << "3. Count Books Never Borrowed\n";
        cout << "4. Find Most Frequently Borrowed Count (Mode)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                computeAverage();
                break;
            case 2:
                findHighLow();
                break;
            case 3:
                countZeroBorrow();
                break;
            case 4:
                findMode();
                break;
            case 5:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
