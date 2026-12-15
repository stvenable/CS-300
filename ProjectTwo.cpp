//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Scott Venable
// Version     : 1.0
// Description : Project Two
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Define a structure to hold course information
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Structure for Binary Search Tree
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

// Helper function to convert strings to account for case sensitive spelling
string toUpperCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

// Helper function to fix leading/trailing whitespace and carriage returns
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Binary Search Tree class definition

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
    bool IsEmpty();
    void Clear();
};

//Default constructor
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

//Helper function to recursively delete nodes
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

//Destructor
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

 //Clear tree before reloading a new file
void BinarySearchTree::Clear() {
    destroyTree(root);
    root = nullptr;
}


//Check if the tree currently has any loaded courses
bool BinarySearchTree::IsEmpty() {
    return root == nullptr;
}

//Traverse the tree in alphanumeric order
void BinarySearchTree::InOrder() {
    inOrder(root);
}

 //Recursive traversal
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
        inOrder(node->right);
    }
}

 //Insert a course into the tree
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}

 //Add a course to a node based on courseNumber
void BinarySearchTree::addNode(Node* node, Course course) {
    // If new courseNumber is smaller, traverse left
    if (course.courseNumber.compare(node->course.courseNumber) < 0) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            addNode(node->left, course);
        }
    }
    // Otherwise, traverse right
    else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            addNode(node->right, course);
        }
    }
}

//Search for a course by courseNumber
Course BinarySearchTree::Search(string courseNumber) {
    Node* current = root;
    string target = toUpperCase(trim(courseNumber));

    while (current != nullptr) {
        if (current->course.courseNumber.compare(target) == 0) {
            return current->course;
        }
        if (target.compare(current->course.courseNumber) < 0) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    Course emptyCourse;
    return emptyCourse;
}

 //Load courses from a CSV file into the Binary Search Tree
bool loadCourses(string csvPath, BinarySearchTree* bst) {
    ifstream file(csvPath);

    if (!file.is_open()) {
        cout << "Error: Can't find file \"" << csvPath << "\"." << endl;
        return false;
    }

    // Clear any previously loaded courses
    bst->Clear();

    string line;
    int count = 0;

    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        if (tokens.size() < 2) {
            cout << "Skipping wrongly confiugerd line " << line << endl;
            continue;
        }

        Course course;
        course.courseNumber = toUpperCase(tokens[0]);
        course.courseTitle = tokens[1];

        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpperCase(tokens[i]));
            }
        }

        bst->Insert(course);
        count++;
    }

    file.close();
    cout << count << " coursese loaded sucessfully." << endl;
    return true;
}

 //Print a course's title and prerequisites
void printCourseInfo(BinarySearchTree* bst, string courseNumber) {
    Course course = bst->Search(courseNumber);

    if (course.courseNumber.empty()) {
        cout << "Course " << courseNumber << " not found." << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.courseTitle << endl;
    cout << "Prerquisites: ";

    if (course.prerequisites.empty()) {
        cout << "none" << endl;
    }
    else {
        for (size_t i = 0; i < course.prerequisites.size(); ++i) {
            string prereqNum = course.prerequisites[i];
            Course prereqCourse = bst->Search(prereqNum);

            cout << prereqNum;
            if (!prereqCourse.courseTitle.empty()) {
                cout << " (" << prereqCourse.courseTitle << ")";
            }

            if (i < course.prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

// Main Method
int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    string fileName;
    string courseKey;
    int choice = 0;

    cout << "Welcome to course planner." << endl;

    while (choice != 9) {
        cout << endl;
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number from the menu." << endl;
            continue;
        }
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Enter the file name: ";
            getline(cin, fileName);
            fileName = trim(fileName);
            loadCourses(fileName, bst);
            break;

        case 2:
            if (bst->IsEmpty()) {
                cout << "Load the course data first." << endl;
            }
            else {
                cout << "Here is a sample schedule:" << endl << endl;
                bst->InOrder();
            }
            break;

        case 3:
            if (bst->IsEmpty()) {
                cout << "Load the course data first." << endl;
            }
            else {
                cout << "What course are you curious about? ";
                getline(cin, courseKey);
                printCourseInfo(bst, courseKey);
            }
            break;

        case 9:
            cout << "Thanks for using the course planner!" << endl;
            break;

        default:
            cout << choice << " not a valid option." << endl;
            break;
        }
    }

    delete bst;
    return 0;
}
