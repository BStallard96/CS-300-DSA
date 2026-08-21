#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Stores information for one course
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Represents one node in the binary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Removes extra spaces from input
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

// Converts a course number to uppercase
string toUpperCase(string text) {
    for (char& character : text) {
        character = static_cast<char>(
            toupper(static_cast<unsigned char>(character))
            );
    }

    return text;
}

// Inserts a course into the binary search tree
void insertCourse(Node*& currentNode, const Course& course) {
    if (currentNode == nullptr) {
        currentNode = new Node(course);
        return;
    }

    if (course.courseNumber < currentNode->course.courseNumber) {
        insertCourse(currentNode->left, course);
    }
    else {
        insertCourse(currentNode->right, course);
    }
}

// Deletes all nodes from the tree
void deleteTree(Node*& currentNode) {
    if (currentNode == nullptr) {
        return;
    }

    deleteTree(currentNode->left);
    deleteTree(currentNode->right);

    delete currentNode;

    currentNode = nullptr;
}

// Searches for one course in the tree
Node* findCourse(Node* root, const string& courseNumber) {
    Node* currentNode = root;

    while (currentNode != nullptr) {

        if (courseNumber == currentNode->course.courseNumber) {
            return currentNode;
        }
        else if (courseNumber < currentNode->course.courseNumber) {
            currentNode = currentNode->left;
        }
        else {
            currentNode = currentNode->right;
        }
    }

    return nullptr;
}

// Loads course information from the CSV file
bool loadCourses(const string& fileName, Node*& root) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: File could not be opened." << endl;
        return false;
    }

    // Clear previously loaded data
    deleteTree(root);

    string line;

    while (getline(file, line)) {

        if (trim(line).empty()) {
            continue;
        }

        stringstream lineStream(line);
        vector<string> fields;
        string field;

        // Separate the line at each comma
        while (getline(lineStream, field, ',')) {
            fields.push_back(trim(field));
        }

        // Every course needs a number and title
        if (fields.size() < 2 ||
            fields[0].empty() ||
            fields[1].empty()) {

            cout << "Error: Invalid course data found in the file." << endl;

            deleteTree(root);

            return false;
        }

        Course course;

        course.courseNumber = toUpperCase(fields[0]);
        course.courseTitle = fields[1];

        // Add any prerequisites
        // Empty fields caused by trailing commas are ignored
        for (size_t i = 2; i < fields.size(); ++i) {

            if (!fields[i].empty()) {
                course.prerequisites.push_back(
                    toUpperCase(fields[i])
                );
            }
        }

        insertCourse(root, course);
    }

    file.close();

    cout << "Course data loaded successfully." << endl;

    return true;
}

// Prints the tree in alphanumeric order
void printInOrder(Node* currentNode) {
    if (currentNode == nullptr) {
        return;
    }

    printInOrder(currentNode->left);

    cout << currentNode->course.courseNumber
        << ", "
        << currentNode->course.courseTitle
        << endl;

    printInOrder(currentNode->right);
}

// Prints all courses
void printCourseList(Node* root) {
    cout << "Here is a sample schedule:" << endl;

    printInOrder(root);
}

// Prints one course and its prerequisites
void printCourseInformation(Node* root, string courseNumber) {
    courseNumber = toUpperCase(trim(courseNumber));

    Node* courseNode = findCourse(root, courseNumber);

    if (courseNode == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    cout << courseNode->course.courseNumber
        << ", "
        << courseNode->course.courseTitle
        << endl;

    if (courseNode->course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;

    for (const string& prerequisiteNumber :
        courseNode->course.prerequisites) {

        Node* prerequisiteNode =
            findCourse(root, prerequisiteNumber);

        if (prerequisiteNode != nullptr) {

            cout << prerequisiteNode->course.courseNumber
                << ", "
                << prerequisiteNode->course.courseTitle
                << endl;
        }
        else {
            cout << prerequisiteNumber << endl;
        }
    }
}

int main() {
    Node* root = nullptr;

    bool dataLoaded = false;

    string menuChoice;

    cout << "Welcome to the course planner." << endl;

    while (menuChoice != "9") {

        cout << endl;
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;

        cout << "What would you like to do? ";

        getline(cin, menuChoice);

        menuChoice = trim(menuChoice);

        // Option 1: Load course data
        if (menuChoice == "1") {

            string fileName;

            cout << "Enter the name of the course data file: ";

            getline(cin, fileName);

            dataLoaded = loadCourses(
                trim(fileName),
                root
            );
        }

        // Option 2: Print all courses
        else if (menuChoice == "2") {

            if (!dataLoaded) {
                cout << "Please load the course data first." << endl;
            }
            else {
                printCourseList(root);
            }
        }

        // Option 3: Print one course
        else if (menuChoice == "3") {

            if (!dataLoaded) {
                cout << "Please load the course data first." << endl;
            }
            else {

                string courseNumber;

                cout << "What course do you want to know about? ";

                getline(cin, courseNumber);

                printCourseInformation(
                    root,
                    courseNumber
                );
            }
        }

        // Option 9: Exit
        else if (menuChoice == "9") {

            cout << "Thank you for using the course planner!"
                << endl;
        }

        // Invalid menu option
        else {

            cout << menuChoice
                << " is not a valid option."
                << endl;
        }
    }

    deleteTree(root);

    return 0;
}