#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Global variables
Node* root = NULL;
Node* temp = NULL;
Node* parent = NULL;
Node* current = NULL;
Node* successor = NULL;
Node* successorParent = NULL;
int value;

// Stack globals for traversals
Node* stackNodes[100];
int top = -1;
Node* nodeForStack = NULL;  // global helper for push/pop

// Function to create a new node
void createNode() {
    current = new Node;
    current->data = value;
    current->left = NULL;
    current->right = NULL;
}

// Insert node
void insertNode() {
    cout << "Enter value to insert: ";
    cin >> value;
    createNode();

    if (root == NULL) {
        root = current;
        cout << "Inserted as root.\n";
        return;
    }

    temp = root;
    parent = NULL;

    while (temp != NULL) {
        parent = temp;
        if (value < temp->data)
            temp = temp->left;
        else if (value > temp->data)
            temp = temp->right;
        else {
            cout << "Duplicate value!\n";
            delete current;
            return;
        }
    }

    if (value < parent->data)
        parent->left = current;
    else
        parent->right = current;

    cout << "Node inserted successfully.\n";
}

// Delete node
void deleteNode() {
    cout << "Enter value to delete: ";
    cin >> value;

    Node* currentNode = root;
    Node* prevNode = NULL;

    while (currentNode != NULL && currentNode->data != value) {
        prevNode = currentNode;
        if (value < currentNode->data)
            currentNode = currentNode->left;
        else
            currentNode = currentNode->right;
    }

    if (currentNode == NULL) {
        cout << "Value not found.\n";
        return;
    }

    // Case 1: No child
    if (currentNode->left == NULL && currentNode->right == NULL) {
        if (currentNode == root)
            root = NULL;
        else if (prevNode->left == currentNode)
            prevNode->left = NULL;
        else
            prevNode->right = NULL;
        delete currentNode;
    }
    // Case 2: One child
    else if (currentNode->left == NULL || currentNode->right == NULL) {
        Node* child = (currentNode->left != NULL) ? currentNode->left : currentNode->right;
        if (currentNode == root)
            root = child;
        else if (prevNode->left == currentNode)
            prevNode->left = child;
        else
            prevNode->right = child;
        delete currentNode;
    }
    // Case 3: Two children
    else {
        successorParent = currentNode;
        successor = currentNode->right;
        while (successor->left != NULL) {
            successorParent = successor;
            successor = successor->left;
        }
        currentNode->data = successor->data;
        if (successorParent->left == successor)
            successorParent->left = successor->right;
        else
            successorParent->right = successor->right;
        delete successor;
    }

    cout << "Value deleted successfully (if existed).\n";
}

// Search node
void searchNode() {
    cout << "Enter value to search: ";
    cin >> value;

    temp = root;
    while (temp != NULL) {
        if (temp->data == value) {
            cout << "Value found.\n";
            return;
        } else if (value < temp->data)
            temp = temp->left;
        else
            temp = temp->right;
    }
    cout << "Value not found.\n";
}

// -------- Stack Functions (No parameters) --------
void push() {
    if (nodeForStack != NULL)
        stackNodes[++top] = nodeForStack;
}

void pop() {
    if (top == -1)
        nodeForStack = NULL;
    else
        nodeForStack = stackNodes[top--];
}

// Inorder traversal
void inorderTraversal() {
    cout << "\nInorder Traversal: ";
    temp = root;
    top = -1;

    while (temp != NULL || top != -1) {
        while (temp != NULL) {
            nodeForStack = temp;
            push();               // push current node
            temp = temp->left;
        }
        pop();                    // pop into nodeForStack
        temp = nodeForStack;
        cout << temp->data << " ";
        temp = temp->right;
    }
    cout << endl;
}

// Preorder traversal
void preorderTraversal() {
    cout << "Preorder Traversal: ";
    if (root == NULL) {
        cout << "Empty tree.\n";
        return;
    }

    top = -1;
    nodeForStack = root;
    push();

    while (top != -1) {
        pop();
        temp = nodeForStack;
        cout << temp->data << " ";

        if (temp->right != NULL) {
            nodeForStack = temp->right;
            push();
        }
        if (temp->left != NULL) {
            nodeForStack = temp->left;
            push();
        }
    }
    cout << endl;
}

// Postorder traversal
void postorderTraversal() {
    cout << "Postorder Traversal: ";
    if (root == NULL) {
        cout << "Empty tree.\n";
        return;
    }

    Node* stack1[100];
    Node* stack2[100];
    int top1 = -1, top2 = -1;

    stack1[++top1] = root;

    while (top1 != -1) {
        temp = stack1[top1--];
        stack2[++top2] = temp;

        if (temp->left != NULL)
            stack1[++top1] = temp->left;
        if (temp->right != NULL)
            stack1[++top1] = temp->right;
    }

    while (top2 != -1)
        cout << stack2[top2--]->data << " ";
    cout << endl;
}

// Display all traversals
void displayTree() {
    if (root == NULL) {
        cout << "Tree is empty.\n";
        return;
    }
    inorderTraversal();
    preorderTraversal();
    postorderTraversal();
}

// Main Menu
int main() {
    int choice;
    do {
        cout << "\n===== BINARY SEARCH TREE MENU =====\n";
        cout << "1. Insert Node\n";
        cout << "2. Delete Node\n";
        cout << "3. Search Node\n";
        cout << "4. Display Tree\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: insertNode(); break;
            case 2: deleteNode(); break;
            case 3: searchNode(); break;
            case 4: displayTree(); break;
            case 5: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
