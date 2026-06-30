//Alexzandrea Joseph
//CS 300 Project Two
//June 22, 2026

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits> //needed for clearing input buffer

using namespace std;


// Course Structure (BST Node)
// each node represents one course and its prerequisites.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
    Course* left;
    Course* right;

    Course() {
        left = nullptr;
        right = nullptr;
    }
};


// BST Class - binary search tree to store and organize the courses.
//this keeps everything sorted automatically

class CourseBST {
private:
    Course* root;

    // Insert helper - standard BST insert based on course number.
    Course* insert(Course* node, Course* newCourse) {
        if (node == nullptr) {
            return newCourse;
        }

        if (newCourse->courseNumber < node->courseNumber) {
            node->left = insert(node->left, newCourse);
        }
        else {
            node->right = insert(node->right, newCourse);
        }

        return node;
    }

    // In-order traversal helper prints courses in sorted order
    void inOrder(Course* node) {
        if (node == nullptr) return;

        inOrder(node->left);
        cout << node->courseNumber << ", " << node->courseTitle << endl;
        inOrder(node->right);
    }

    // Search helper finds a course by its number
    Course* search(Course* node, string courseNumber) {
        if (node == nullptr) return nullptr;

        if (node->courseNumber == courseNumber) {
            return node;
        }

        if (courseNumber < node->courseNumber) {
            return search(node->left, courseNumber);
        }
        else {
            return search(node->right, courseNumber);
        }
    }
public:
    CourseBST() {
        root = nullptr;
    }
    //publlic insert wrapper
    void insertCourse(Course* newCourse) {
        root = insert(root, newCourse);
    }
    //print full sorted course list
    void printCourseList() {
        cout << "Here is a sample schedule:" << endl;
        inOrder(root);
    }
    //print one courses info and prerequisites
    void printCourseInfo(string courseNumber) {
        Course* course = search(root, courseNumber);

        if (course == nullptr) {
            cout << "Course not found." << endl;
            return;
        }

        cout << course->courseNumber << ", " << course->courseTitle << endl;

        if (course->prerequisites.empty()) {
            cout << "Prerequisites: None" << endl;
        }
        else {
            cout << "Prerequisites: ";
            for (int i = 0; i < course->prerequisites.size(); i++) {
                cout << course->prerequisites[i];
                if (i < course->prerequisites.size() - 1) cout << ", ";
            }
            cout << endl;
        }
    }
};


// Load CSV File Into BST
//reads each line, splits fields, builds course objects.
void loadData(string filename, CourseBST& bst) {
    ifstream file(filename);
    //basic file error handling
    if (!file.is_open()) {
        cout << "ERROR: Could not open file." << endl;
        return;
    }

    string line;
    //read file line by line
    while (getline(file, line)) {
        stringstream ss(line);
        string token;

        Course* course = new Course();

        // Course number
        getline(ss, token, ',');
        course->courseNumber = token;

        // Course title
        getline(ss, token, ',');
        course->courseTitle = token;

        // Prerequisites
        while (getline(ss, token, ',')) {
            if (!token.empty()) {
                course->prerequisites.push_back(token);
            }
        }

        bst.insertCourse(course); //insert into BST
    }

    file.close();
    cout << "Data loaded successfully." << endl;
}


// Main Menu. keeping it separate keeps main() cleaner

void displayMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
}


// Main Program loop to handle use input and connect everything together

int main() {

    cout << "Welcome to the course planner." << endl;

    CourseBST bst;
    bool dataLoaded = false;

    int choice;

    while (true) {
        displayMenu();
        cout << "What would you like to do? ";
        cin >> choice;

        if (choice == 1) { // option 1 loads csv file into BST
            string filename;
            cout << "Enter the file name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); //clear leftover input so getline works correctly
            getline(cin, filename); //read full filename including spaces

            loadData(filename, bst);
            dataLoaded = true;
        }
        else if (choice == 2) { //option 2 prints sorted course list
            if (!dataLoaded) {
                cout << "Please load data first." << endl;
            }
            else {
                bst.printCourseList();
            }
        }
        else if (choice == 3) { //option 3 prints one course's info
            if (!dataLoaded) {
                cout << "Please load data first." << endl;
            }
            else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                cin >> courseNumber;

                // Convert to uppercase
                transform(courseNumber.begin(), courseNumber.end(), courseNumber.begin(), ::toupper);

                bst.printCourseInfo(courseNumber);
            }
        }
        else if (choice == 9) { //option 9 exits the program
            cout << "Thank you for using the course planner!" << endl;
            break;
        }
        else { //any other input is invalid
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}