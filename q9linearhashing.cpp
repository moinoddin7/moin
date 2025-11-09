#include <iostream>
using namespace std;

int hashTable[10];   // -1 = empty, -2 = deleted, otherwise stores key
int sizeHT = 10;     // Fixed size
int keyInput;        // Global key input variable

// Initialize hash table
void initialize() {
    for (int i = 0; i < sizeHT; i++) {
        hashTable[i] = -1;   // mark all slots empty
    }
}

// Hash function using division method (uses global keyInput)
int hashFunction() {
    return keyInput % sizeHT;
}

// Insert a key using linear probing (no bools)
void insertKey() {
    cout << "Enter key to insert: ";
    cin >> keyInput;

    int index = hashFunction();

    // Try at most sizeHT slots
    for (int i = 0; i < sizeHT; i++) {
        int pos = (index + i) % sizeHT;

        // Empty or previously deleted slot — place it here
        if (hashTable[pos] == -1 || hashTable[pos] == -2) {
            hashTable[pos] = keyInput;
            cout << "Inserted key " << keyInput << " at index " << pos << endl;
            return; // done
        }
        // else keep probing
    }

    // If loop finishes, table is full
    cout << "Hash table is full! Cannot insert key.\n";
}

// Search for a key (no bools)
void searchKey() {
    cout << "Enter key to search: ";
    cin >> keyInput;

    int index = hashFunction();

    for (int i = 0; i < sizeHT; i++) {
        int pos = (index + i) % sizeHT;

        if (hashTable[pos] == keyInput) {
            cout << "Key " << keyInput << " found at index " << pos << endl;
            return; // found
        }
        if (hashTable[pos] == -1) {
            // Hit an empty slot => key was never inserted along this probe chain
            cout << "Key not found.\n";
            return;
        }
        // If slot is -2 (deleted) or holds another key, keep probing
    }

    // Searched all slots
    cout << "Key not found.\n";
}

// Delete a key (no bools)
void deleteKey() {
    cout << "Enter key to delete: ";
    cin >> keyInput;

    int index = hashFunction();

    for (int i = 0; i < sizeHT; i++) {
        int pos = (index + i) % sizeHT;

        if (hashTable[pos] == keyInput) {
            hashTable[pos] = -2; // mark as deleted
            cout << "Key " << keyInput << " deleted from index " << pos << endl;
            return; // done
        }
        if (hashTable[pos] == -1) {
            // Empty slot reached => key not present
            cout << "Key not found. Cannot delete.\n";
            return;
        }
        // else keep probing
    }

    cout << "Key not found. Cannot delete.\n";
}

// Display the hash table
void displayTable() {
    cout << "\n--- Hash Table ---\n";
    for (int i = 0; i < sizeHT; i++) {
        cout << "Index " << i << ": ";
        if (hashTable[i] == -1)
            cout << "Empty";
        else if (hashTable[i] == -2)
            cout << "Deleted";
        else
            cout << hashTable[i];
        cout << endl;
    }
}

// Main program
int main() {
    int choice;
    initialize();

    do {
        cout << "\n===== HASH TABLE MENU =====\n";
        cout << "1. Insert Key\n";
        cout << "2. Search Key\n";
        cout << "3. Delete Key\n";
        cout << "4. Display Table\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: insertKey(); break;
            case 2: searchKey(); break;
            case 3: deleteKey(); break;
            case 4: displayTable(); break;
            case 5: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
