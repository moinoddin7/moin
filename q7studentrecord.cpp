#include <iostream>
using namespace std;

// Structure for each student node
struct Student {
    int rollNo;
    string name;
    float marks;
    Student* next;
};

Student* head = NULL;  // Start of the linked list

// Function to add a new student record
void addStudent() {
    Student* newStudent = new Student;
    cout << "Enter Roll Number: ";
    cin >> newStudent->rollNo;
    cout << "Enter Name: ";
    cin >> newStudent->name;
    cout << "Enter Marks: ";
    cin >> newStudent->marks;

    newStudent->next = NULL;

    if (head == NULL) {
        head = newStudent;
    } else {
        Student* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newStudent;
    }
    cout << "Student record added successfully!\n";
}

// Function to display all student records
void displayStudents() {
    if (head == NULL) {
        cout << "No records found.\n";
        return;
    }

    Student* temp = head;
    cout << "\n--- Student Records ---\n";
    while (temp != NULL) {
        cout << "Roll No: " << temp->rollNo
             << " | Name: " << temp->name
             << " | Marks: " << temp->marks << endl;
        temp = temp->next;
    }
}

// Function to search a student by Roll Number
void searchStudent() {
    if (head == NULL) {
        cout << "No records to search.\n";
        return;
    }

    int roll;
    cout << "Enter Roll Number to search: ";
    cin >> roll;

    Student* temp = head;
    while (temp != NULL) {
        if (temp->rollNo == roll) {
            cout << "Record Found!\n";
            cout << "Roll No: " << temp->rollNo
                 << " | Name: " << temp->name
                 << " | Marks: " << temp->marks << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Student with Roll No " << roll << " not found.\n";
}

// Function to delete a student by Roll Number
void deleteStudent() {
    if (head == NULL) {
        cout << "No records to delete.\n";
        return;
    }

    int roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    Student* temp = head;
    Student* prev = NULL;

    while (temp != NULL && temp->rollNo != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Student not found.\n";
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    delete temp;
    cout << "Student record deleted successfully.\n";
}

// Function to update a student's marks or name
void updateStudent() {
    if (head == NULL) {
        cout << "No records to update.\n";
        return;
    }

    int roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;

    Student* temp = head;
    while (temp != NULL) {
        if (temp->rollNo == roll) {
            cout << "Enter new name: ";
            cin >> temp->name;
            cout << "Enter new marks: ";
            cin >> temp->marks;
            cout << "Record updated successfully.\n";
            return;
        }
        temp = temp->next;
    }
    cout << "Student with Roll No " << roll << " not found.\n";
}

// Function to sort students based on roll number or marks
void sortStudents() {
    if (head == NULL || head->next == NULL) {
        cout << "Not enough records to sort.\n";
        return;
    }

    int choice, order;
    cout << "\nSort by:\n1. Roll Number\n2. Marks\nEnter choice: ";
    cin >> choice;
    cout << "Order:\n1. Ascending\n2. Descending\nEnter choice: ";
    cin >> order;

    for (Student* i = head; i != NULL; i = i->next) {
        for (Student* j = i->next; j != NULL; j = j->next) {
            bool swapCondition = false;

            if (choice == 1) {  // Sort by Roll No
                if ((order == 1 && i->rollNo > j->rollNo) ||
                    (order == 2 && i->rollNo < j->rollNo))
                    swapCondition = true;
            } else {  // Sort by Marks
                if ((order == 1 && i->marks > j->marks) ||
                    (order == 2 && i->marks < j->marks))
                    swapCondition = true;
            }

            if (swapCondition) {
                // Swap data (not pointers)
                int tempRoll = i->rollNo;
                string tempName = i->name;
                float tempMarks = i->marks;

                i->rollNo = j->rollNo;
                i->name = j->name;
                i->marks = j->marks;

                j->rollNo = tempRoll;
                j->name = tempName;
                j->marks = tempMarks;
            }
        }
    }

    cout << "Records sorted successfully!\n";
}

// Main program
int main() {
    int choice;

    do {
        cout << "\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Search Student by Roll Number\n";
        cout << "4. Delete Student Record\n";
        cout << "5. Update Student Record\n";
        cout << "6. Sort Records\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                updateStudent();
                break;
            case 6:
                sortStudents();
                break;
            case 7:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 7);

    return 0;
}
