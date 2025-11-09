#include <iostream>
using namespace std;

struct Node {
    int key;
    int value;
    Node* next;
};

Node* hashTable[10];  // Hash table with chaining
int sizeHT = 10;
int keyInput, valueInput; // Global variables for input

// Initialize hash table
void initialize() {
    for (int i = 0; i < sizeHT; i++) {
        hashTable[i] = NULL;
    }
}

// Hash function (uses global keyInput)
int hashFunction() {
    return keyInput % sizeHT;
}

// Insert key-value pair
void insertKey() {
    cout << "Enter key (integer): ";
    cin >> keyInput;
    cout << "Enter value (integer): ";
    cin >> valueInput;

    int index = hashFunction();

    Node* newNode = new Node;
    newNode->key = keyInput;
    newNode->value = valueInput;
    newNode->next = NULL;

    if (hashTable[index] == NULL) {
        hashTable[index] = newNode;  // first node
    } else {
        Node* temp = hashTable[index];
        while (temp->next != NULL) {
            if (temp->key == keyInput) { // if key already exists
                cout << "Key already exists. Updating value.\n";
                temp->value = valueInput;
                delete newNode;
                return;
            }
            temp = temp->next;
        }
        temp->next = newNode;
    }

    cout << "Inserted (" << keyInput << ", " << valueInput << ") at index " << index << endl;
}

// Search for a key
void searchKey() {
    cout << "Enter key to search: ";
    cin >> keyInput;

    int index = keyInput % sizeHT;
    Node* temp = hashTable[index];

    while (temp != NULL) {
        if (temp->key == keyInput) {
            cout << "Key found! Value = " << temp->value << endl;
            return;
        }
        temp = temp->next;
    }

    cout << "Key not found.\n";
}

// Delete a key
void deleteKey() {
    cout << "Enter key to delete: ";
    cin >> keyInput;

    int index = keyInput % sizeHT;
    Node* temp = hashTable[index];
    Node* prev = NULL;

    while (temp != NULL) {
        if (temp->key == keyInput) {
            if (prev == NULL)
                hashTable[index] = temp->next;
            else
                prev->next = temp->next;

            delete temp;
            cout << "Key deleted successfully.\n";
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    cout << "Key not found.\n";
}

// Display the hash table
void displayTable() {
    cout << "\n--- Hash Table ---\n";
    for (int i = 0; i < sizeHT; i++) {
        cout << "Index " << i << ": ";
        Node* temp = hashTable[i];
        if (temp == NULL) {
            cout << "Empty";
        } else {
            while (temp != NULL) {
                cout << "(" << temp->key << "," << temp->value << ") -> ";
                temp = temp->next;
            }
            cout << "NULL";
        }
        cout << endl;
    }
}

// Main function
int main() {
    int choice;
    initialize();

    do {
        cout << "\n===== HASH TABLE MENU =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Display Table\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                insertKey();
                break;
            case 2:
                searchKey();
                break;
            case 3:
                deleteKey();
                break;
            case 4:
                displayTable();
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
