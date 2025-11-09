#include <iostream>
using namespace std;

string eventQueue[100];   // Array to store event names
int frontIndex = -1;      // Points to front of queue
int rearIndex = -1;       // Points to rear of queue
int maxSize = 100;        // Maximum queue size

// Function to add an event to the queue
void addEvent() {
    if (rearIndex == maxSize - 1) {
        cout << "Event queue is full! Cannot add more events.\n";
        return;
    }

    string eventName;
    cout << "Enter event name to add (single word): ";
    cin >> eventName;  // using simple cin, not getline

    if (frontIndex == -1)  // Queue was empty
        frontIndex = 0;

    rearIndex++;
    eventQueue[rearIndex] = eventName;

    cout << "Event '" << eventName << "' added to the queue.\n";
}

// Function to process (remove) the next event
void processNextEvent() {
    if (frontIndex == -1 || frontIndex > rearIndex) {
        cout << "No events to process.\n";
        frontIndex = rearIndex = -1; // reset to empty
        return;
    }

    cout << "Processing event: " << eventQueue[frontIndex] << endl;
    frontIndex++;

    if (frontIndex > rearIndex) {
        frontIndex = rearIndex = -1; // queue becomes empty
    }
}

// Function to display all pending events
void displayPendingEvents() {
    if (frontIndex == -1 || frontIndex > rearIndex) {
        cout << "No pending events.\n";
        return;
    }

    cout << "Pending Events in Queue:\n";
    for (int i = frontIndex; i <= rearIndex; i++) {
        cout << (i - frontIndex + 1) << ". " << eventQueue[i] << endl;
    }
}

// Function to cancel an event
void cancelEvent() {
    if (frontIndex == -1 || frontIndex > rearIndex) {
        cout << "No events to cancel.\n";
        return;
    }

    string cancelName;
    cout << "Enter event name to cancel: ";
    cin >> cancelName;  // using cin only

    int found = 0;
    for (int i = frontIndex; i <= rearIndex; i++) {
        if (eventQueue[i] == cancelName) {
            for (int j = i; j < rearIndex; j++) {
                eventQueue[j] = eventQueue[j + 1];  // shift elements left
            }
            rearIndex--;
            found = 1;
            cout << "Event '" << cancelName << "' has been canceled.\n";
            break;
        }
    }

    if (found == 0)
        cout << "Event not found or already processed.\n";

    if (frontIndex > rearIndex)
        frontIndex = rearIndex = -1;
}

// Main program
int main() {
    int choice;

    do {
        cout << "\n===== REAL-TIME EVENT PROCESSING SYSTEM =====\n";
        cout << "1. Add an Event\n";
        cout << "2. Process Next Event\n";
        cout << "3. Display Pending Events\n";
        cout << "4. Cancel an Event\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addEvent();
                break;
            case 2:
                processNextEvent();
                break;
            case 3:
                displayPendingEvents();
                break;
            case 4:
                cancelEvent();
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
