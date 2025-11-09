#include <iostream>
using namespace std;

int adjMatrix[10][10];     // Adjacency matrix for DFS
int visitedDFS[10];        // Visited array for DFS
int vertices;              // Number of locations

// For BFS (Adjacency List)
int adjList[10][10];       
int adjCount[10];
int queueArr[10];
int frontIndex = -1, rearIndex = -1;
int visitedBFS[10];

// Function to create the graph
void createGraph() {
    cout << "Enter number of locations: ";
    cin >> vertices;

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            adjMatrix[i][j] = 0;
        }
        adjCount[i] = 0;
    }

    cout << "\nEnter connections between locations:\n";
    cout << "Example: A B means there is a route between A and B\n";
    cout << "Enter X X to stop.\n";

    char u, v;
    while (true) {
        cin >> u >> v;
        if (u == 'X' && v == 'X')
            break;

        int i = u - 'A';
        int j = v - 'A';

        adjMatrix[i][j] = 1;
        adjMatrix[j][i] = 1;

        adjList[i][adjCount[i]++] = j;
        adjList[j][adjCount[j]++] = i;
    }
}

// DFS using adjacency matrix
void DFS() {
    char start;
    cout << "Enter starting location: ";
    cin >> start;

    int s = start - 'A';
    int stackArr[10];
    int top = -1;

    for (int i = 0; i < vertices; i++)
        visitedDFS[i] = 0;

    stackArr[++top] = s;
    visitedDFS[s] = 1;

    cout << "DFS Traversal: ";
    while (top != -1) {
        int node = stackArr[top--];
        cout << char(node + 'A') << " ";

        for (int i = vertices - 1; i >= 0; i--) {
            if (adjMatrix[node][i] == 1 && visitedDFS[i] == 0) {
                stackArr[++top] = i;
                visitedDFS[i] = 1;
            }
        }
    }
    cout << endl;
}

// BFS using adjacency list
void BFS() {
    char start;
    cout << "Enter starting location: ";
    cin >> start;

    int s = start - 'A';

    for (int i = 0; i < vertices; i++)
        visitedBFS[i] = 0;

    frontIndex = rearIndex = -1;
    queueArr[++rearIndex] = s;
    visitedBFS[s] = 1;

    cout << "BFS Traversal: ";
    while (frontIndex != rearIndex) {
        int node = queueArr[++frontIndex];
        cout << char(node + 'A') << " ";

        for (int i = 0; i < adjCount[node]; i++) {
            int next = adjList[node][i];
            if (visitedBFS[next] == 0) {
                queueArr[++rearIndex] = next;
                visitedBFS[next] = 1;
            }
        }
    }
    cout << endl;
}

// Display adjacency matrix
void displayMatrix() {
    cout << "\nAdjacency Matrix:\n  ";
    for (int i = 0; i < vertices; i++)
        cout << char('A' + i) << " ";
    cout << endl;

    for (int i = 0; i < vertices; i++) {
        cout << char('A' + i) << " ";
        for (int j = 0; j < vertices; j++) {
            cout << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }
}

// Display adjacency list
void displayList() {
    cout << "\nAdjacency List:\n";
    for (int i = 0; i < vertices; i++) {
        cout << char('A' + i) << " -> ";
        for (int j = 0; j < adjCount[i]; j++) {
            cout << char('A' + adjList[i][j]) << " ";
        }
        cout << endl;
    }
}

// Main program
int main() {
    int choice;

    do {
        cout << "\n===== CITY ROUTE GRAPH SYSTEM =====\n";
        cout << "1. Create Graph\n";
        cout << "2. Display Adjacency Matrix\n";
        cout << "3. Display Adjacency List\n";
        cout << "4. Perform DFS (Adjacency Matrix)\n";
        cout << "5. Perform BFS (Adjacency List)\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createGraph();
                break;
            case 2:
                displayMatrix();
                break;
            case 3:
                displayList();
                break;
            case 4:
                DFS();
                break;
            case 5:
                BFS();
                break;
            case 6:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
