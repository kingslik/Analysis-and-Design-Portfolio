//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Alex Wyatt
// Description : ABCU Advising Assistance Program using a Binary Search Tree
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

//============================================================================
// Global definitions and structures
//============================================================================

// Structure to hold course information
struct Course {
    string courseNumber;
    string name;
    vector<string> prerequisites;
};

// Internal structure for tree node
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Initialize with a course
    Node(Course aCourse) : Node() {
        course = aCourse;
    }
};

//============================================================================
// Binary Search Tree class definition
//============================================================================

class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrder();
    void Insert(Course course);
    Course Search(string courseNumber);
};

// Default constructor
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

// Destructor
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

// Recursive destructor to prevent memory leaks
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Traverse the tree in order (Alphanumeric)
void BinarySearchTree::InOrder() {
    inOrder(root);
}

// Insert a course into the tree
void BinarySearchTree::Insert(Course course) {
    // If tree is empty, new node becomes root
    if (root == nullptr) {
        root = new Node(course);
    } else {
        // Otherwise, find the correct spot using recursion
        addNode(root, course);
    }
}

// Search for a course by its course number
Course BinarySearchTree::Search(string courseNumber) {
    Node* current = root;

    while (current != nullptr) {
        // If match found, return the course
        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }
        // If target is smaller than current, go left
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        } 
        // Otherwise go right
        else {
            current = current->right;
        }
    }

    // Return an empty course if not found
    Course emptyCourse;
    return emptyCourse;
}

// Recursive insertion logic
void BinarySearchTree::addNode(Node* node, Course course) {
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        } else {
            addNode(node->left, course);
        }
    } else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        } else {
            addNode(node->right, course);
        }
    }
}

// Recursive in-order traversal to print the alphanumeric list
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.name << endl;
        inOrder(node->right);
    }
}

//============================================================================
// Helper Functions
//============================================================================

// Helper string function to split CSV lines by delimiter
vector<string> splitLine(const string& line, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(line);
    while (getline(tokenStream, token, delimiter)) {
        // Remove carriage returns that can mess up formatting
        token.erase(remove(token.begin(), token.end(), '\r'), token.end());
        // Add non-empty tokens to the list
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }
    return tokens;
}

// Helper function to capitalize a string for case-insensitive searching
string toUpperCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

// Load courses from the CSV file into the BST
void loadCourses(string csvPath, BinarySearchTree* bst) {
    ifstream file(csvPath);
    
    // Check if the file opened successfully
    if (!file.is_open()) {
        cout << "Error: Could not open file " << csvPath << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        vector<string> tokens = splitLine(line, ',');
        
        // A valid line must have at least a course number and a name
        if (tokens.size() < 2) {
            continue; 
        }

        Course course;
        course.courseNumber = tokens[0];
        course.name = tokens[1];

        // Any remaining tokens are prerequisites
        for (size_t i = 2; i < tokens.size(); ++i) {
            course.prerequisites.push_back(tokens[i]);
        }

        bst->Insert(course);
    }
    
    file.close();
    cout << "Data Structure loaded." << endl;
}

//============================================================================
// Main Program
//============================================================================

int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    string userInput;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << "\n  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << "\nWhat would you like to do? ";
        
        cin >> userInput;

        // Ensure the input is treated as a valid integer choice
        try {
            choice = stoi(userInput);
        } catch (const invalid_argument& e) {
            choice = 0; // Invalid input triggers the default case
        }

        switch (choice) {
            case 1: {
                string fileName;
                cout << "Enter the file name to load (e.g., CS 300 ABCU_Advising_Program_Input.csv): ";
                cin.ignore();
                getline(cin, fileName);
                loadCourses(fileName, bst);
                break;
            }
            case 2:
                cout << "Here is a sample schedule:" << endl << endl;
                bst->InOrder();
                break;
            case 3: {
                string courseKey;
                cout << "What course do you want to know about? ";
                cin >> courseKey;
                
                // Convert to uppercase so "csci400" matches "CSCI400"
                courseKey = toUpperCase(courseKey);
                Course course = bst->Search(courseKey);

                if (!course.courseNumber.empty()) {
                    cout << endl << course.courseNumber << ", " << course.name << endl;
                    cout << "Prerequisites: ";
                    
                    if (course.prerequisites.empty()) {
                        cout << "None" << endl;
                    } else {
                        // Loop through and print prerequisites, separated by commas
                        for (size_t i = 0; i < course.prerequisites.size(); ++i) {
                            cout << course.prerequisites[i];
                            if (i != course.prerequisites.size() - 1) {
                                cout << ", ";
                            }
                        }
                        cout << endl;
                    }
                } else {
                    cout << "Course not found." << endl;
                }
                break;
            }
            case 9:
                cout << "\nThank you for using the course planner!" << endl;
                break;
            default:
                cout << endl << userInput << " is not a valid option." << endl;
                break;
        }
    }

    // Clean up memory
    delete bst;
    return 0;
}
