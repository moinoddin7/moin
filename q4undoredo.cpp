#include <iostream>
using namespace std;

string undoStack[100];   // Stack for document changes
string redoStack[100];   // Stack for undone actions
int topUndo = -1;        // Top index of undo stack
int topRedo = -1;        // Top index of redo stack

string currentText = ""; // Current state of document

// Function to make a change in the document
void makeChange() {
    string newChange;
    cout << "Enter the new text (single word): ";
    cin >> newChange;

    // Push current text to undo stack
    if (topUndo < 99) {
        topUndo++;
        undoStack[topUndo] = currentText;
    }

    // Clear redo stack when new change is made
    topRedo = -1;

    // Update document text
    currentText = newChange;

    cout << "Change applied successfully!\n";
}

// Function to undo the most recent change
void undoAction() {
    if (topUndo == -1) {
        cout << "Nothing to undo.\n";
        return;
    }

    // Push current text to redo stack
    if (topRedo < 99) {
        topRedo++;
        redoStack[topRedo] = currentText;
    }

    // Pop from undo stack and make it current text
    currentText = undoStack[topUndo];
    topUndo--;

    cout << "Undo performed successfully!\n";
}

// Function to redo the most recently undone change
void redoAction() {
    if (topRedo == -1) {
        cout << "Nothing to redo.\n";
        return;
    }

    // Push current text to undo stack
    if (topUndo < 99) {
        topUndo++;
        undoStack[topUndo] = currentText;
    }

    // Pop from redo stack and make it current text
    currentText = redoStack[topRedo];
    topRedo--;

    cout << "Redo performed successfully!\n";
}

// Function to display the current document state
void displayDocument() {
    cout << "Current Document Text: " << currentText << endl;
}

// Main program
int main() {
    int choice;

    do {
        cout << "\n===== REAL-TIME UNDO/REDO SYSTEM =====\n";
        cout << "1. Make a Change\n";
        cout << "2. Undo Action\n";
        cout << "3. Redo Action\n";
        cout << "4. Display Document State\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                makeChange();
                break;
            case 2:
                undoAction();
                break;
            case 3:
                redoAction();
                break;
            case 4:
                displayDocument();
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
