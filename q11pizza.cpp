#include <iostream>
using namespace std;

int n;                        // Number of locations
int cost[10][10];             // Cost/time between locations
int visited[10];              // Visited array
int totalCost = 0;            // Total minimum time

// Function to input graph
void inputGraph() {
    cout << "Enter number of locations: ";
    cin >> n;

    cout << "Enter the time (in minutes) between locations:\n";
    cout << "Enter 0 if there is no direct path between them.\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
            if (cost[i][j] == 0)
                cost[i][j] = 999; // Infinity representation
        }
    }
}

// Function to display the cost matrix
void displayMatrix() {
    cout << "\nTime Matrix (in minutes):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (cost[i][j] == 999)
                cout << "∞ ";
            else
                cout << cost[i][j] << " ";
        }
        cout << endl;
    }
}

// Prim's Algorithm to find Minimum Spanning Tree (MST)
void primsAlgorithm() {
    int edgeCount = 0;
    totalCost = 0;

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    visited[0] = 1; // Start from location 0 (Pizza Shop)

    cout << "\nEdges in Minimum Time Delivery Route:\n";

    while (edgeCount < n - 1) {
        int min = 999;
        int a = -1, b = -1;

        for (int i = 0; i < n; i++) {
            if (visited[i]) {
                for (int j = 0; j < n; j++) {
                    if (!visited[j] && cost[i][j] < min) {
                        min = cost[i][j];
                        a = i;
                        b = j;
                    }
                }
            }
        }

        if (a != -1 && b != -1) {
            cout << "Location " << char('A' + a)
                 << " -> Location " << char('A' + b)
                 << " : " << min << " minutes\n";
            totalCost += min;
            visited[b] = 1;
            edgeCount++;
        }
    }

    cout << "\nTotal Minimum Delivery Time: " << totalCost << " minutes\n";
}

// Main Program
int main() {
    int choice;

    do {
        cout << "\n===== PIZZA DELIVERY MINIMUM TIME SYSTEM =====\n";
        cout << "1. Input Delivery Locations and Time\n";
        cout << "2. Display Time Matrix\n";
        cout << "3. Find Minimum Delivery Time (Prim’s Algorithm)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                inputGraph();
                break;
            case 2:
                displayMatrix();
                break;
            case 3:
                primsAlgorithm();
                break;
            case 4:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
