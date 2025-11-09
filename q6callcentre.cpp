#include <iostream>
using namespace std;

int customerIDs[100];     // To store customer IDs
int callTimes[100];       // To store call times (in minutes)
int frontIndex = -1;      // Points to the first call
int rearIndex = -1;       // Points to the last call
int maxSize = 100;        // Maximum queue size

// Function to add a call to the queue
void addCall() {
    if (rearIndex == maxSize - 1) {
        cout << "Queue is full! Cannot add more calls.\n";
        return;
    }

    int id, time;
    cout << "Enter Customer ID: ";
    cin >> id;
    cout << "Enter Call Time (in minutes): ";
    cin >> time;

    if (frontIndex == -1)  // If queue was empty
        frontIndex = 0;

    rearIndex++;
    customerIDs[rearIndex] = id;
    callTimes[rearIndex] = time;

    cout << "Call from Customer ID " << id << " added to the queue.\n";
}

// Function to answer and remove the first call
void answerCall() {
    if (frontIndex == -1 || frontIndex > rearIndex) {
        cout << "No calls to answer. Queue is empty.\n";
        frontIndex = rearIndex = -1;
        return;
    }

    cout << "Answering Call:\n";
    cout << "Customer ID: " << customerIDs[frontIndex] << endl;
    cout << "Call Time: " << callTimes[frontIndex] << " minutes\n";

    frontIndex++; // Move to next call

    if (frontIndex > rearIndex) {
        frontIndex = rearIndex = -1; // Reset queue if empty
    }
}

// Function to view all calls currently in the queue
void viewQueue() {
    if (frontIndex == -1 || frontIndex > rearIndex) {
        cout << "No calls in the queue.\n";
        return;
    }

    cout << "Current Calls in Queue:\n";
    for (int i = frontIndex; i <= rearIndex; i++) {
        cout << "Customer ID: " << customerIDs[i]
             << " | Call Time: " << callTimes[i] << " minutes\n";
    }
}

// Function to check if the queue is empty
void isQueueEmpty() {
    if (frontIndex == -1 || frontIndex > rearIndex)
        cout << "Yes, the queue is empty.\n";
    else
        cout << "No, there are calls waiting in the queue.\n";
}

// Main Program
int main() {
    int choice;

    do {
        cout << "\n===== CALL CENTER QUEUE SYSTEM =====\n";
        cout << "1. Add a Call\n";
        cout << "2. Answer Next Call\n";
        cout << "3. View All Calls in Queue\n";
        cout << "4. Check if Queue is Empty\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addCall();
                break;
            case 2:
                answerCall();
                break;
            case 3:
                viewQueue();
                break;
            case 4:
                isQueueEmpty();
                break;
            case 5:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
