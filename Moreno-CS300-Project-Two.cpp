//============================================================================
// Name: Moreno-CS300-Project-Two.cpp
// Author: Alex Moreno
// Date: 2026-12-10
// Description: CS 300 Project Two - Computer Science Courses
//============================================================================

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

//============================================================================
// Course structure to hold course information
//============================================================================

struct Course 
{
    string courseNumber;
    string name;
    vector<string> prerequisites;
};

//============================================================================
// Class to manage the list of courses
//============================================================================

class coursesList
{
    private:
        vector<Course> courses;
        string fileName;
		bool validPrerequisites(const vector<Course>& courses);

    public:
		void printProgramHeader() const;
		bool empty() const;
		void setFileName(string& name);
        string getFileName();
        ifstream openFile(string& name);
		string loadDefaultFile();
		const vector<Course>& getCourses() const;
		void parseCSV(ifstream& file);
		void printCourseList(const vector<Course>& courses);
		Course searchCourse(const vector<Course>& courses, const string& courseNumber);
};

//============================================================================
// Internal helper function definition
//============================================================================

// Function to validate that all prerequisite course numbers exist in the course list
bool coursesList::validPrerequisites(const vector<Course>& courses) {
	for (const Course& course : courses) {
		for (const string& prereq : course.prerequisites) {
			bool found = false;
			for (const Course& courseToCheck : courses) {
				if (courseToCheck.courseNumber == prereq) {
					found = true;
					break;
				}
			}
			if (!found) {
				cout << "Error: Prerequisite " << prereq << " for course " << course.courseNumber << " does not exist." << endl;
				return false;
			}
		}
	}
	return true;
}

//============================================================================
// Program Header function definition
//============================================================================
void coursesList::printProgramHeader() const{
	cout << "===============================================" << endl;
	cout << "Welcome to the Computer Science Course Planner!" << endl;
	cout << "===============================================" << endl << endl;
}

//============================================================================
// Global helper function definitions
//============================================================================

// Function to validate the file name
bool isValidFileName(const string& name) {
	if (name.empty()) {
		return false;
	}
	if (!name.ends_with(".csv")) {
		return false;
	}
	return true;
}

//============================================================================
// Public member function definitions
//============================================================================

// Function to check if the courses list is empty
bool coursesList::empty() const {
	return courses.empty();
}

// Function to set the file name after validating it
void coursesList::setFileName(string& name) {
	while (!isValidFileName(name)) {
		cout << "Error: Invalid file name. File name must not be empty and must end with .csv" << endl;
		if (!getline(cin, name)) {
			return;
		}
	}
    this->fileName = name;
}

// Function to get the file name
string coursesList::getFileName() {
	return this->fileName;
}

// Function to open the file and return an ifstream object
ifstream coursesList::openFile(string& name) {
	ifstream file;
	file.open(name);
	if (!file.is_open()) {
		throw runtime_error("Error: Could not open file " + name);
	}
	return file;
}

// Function to load the default file or prompt for a custom file name
// Primarily used for testing purposes while developing the program.
string coursesList::loadDefaultFile() {
	const string defaultFileName = "CS 300 ABCU_Advising_Program_Input.csv";
	string answer;
	// Loop until valid input is received
	while (true) {
		cout << "Would you like to load the default file: "
			<< defaultFileName << " (Y / N)? ";
		// Check for input error
		if (!getline(cin, answer)) {
			return "";
		}
		// If the user wants to load the default file
		if (answer == "Y" || answer == "y") {
			return defaultFileName;
		}
		// If the user wants to load a custom file
		if (answer == "N" || answer == "n") {
			string customFileName;
			cout << "Enter the name of the file to read: ";
			getline(cin, customFileName);
			return customFileName;
		}
		cout << "Error: Invalid input. Please enter Y or N." << endl;
	}
}

// Function to get the vector of courses
const vector<Course>& coursesList::getCourses() const {
	return courses;
}

// Function to parse the CSV file and populate the courses vector
void coursesList::parseCSV(ifstream& file) {
	vector<Course> courseList;
	string line;
	int lineNumber = 0;
	// While loop to read each line of the file
	while (getline(file, line)) {
		lineNumber++;
		// Remove carriage return character if present
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		stringstream ss(line);
		string cell;
		vector<string> row;
		// While loop to read each cell of the line
		while (getline(ss, cell, ',')) {
			row.push_back(cell);
		}
		// Check if the row has at least two columns (course number and name)
		if (row.size() < 2) {
			throw  runtime_error("Error: Missing course information on line " + to_string(lineNumber));
			continue;
		}
		// Check if the course number or name is empty
		if (row.at(0).empty() or row.at(1).empty()) {
			throw runtime_error("Error: Missing course information on line " + to_string(lineNumber));
			continue;
		}
		Course course;
		course.courseNumber = row.at(0);
		course.name = row.at(1);
		// Loop through the remaining columns for prerequisites
		for (size_t i = 2; i < row.size(); ++i) {
			if (row[i].find_first_not_of(" \t\r\n") != string::npos) {
				course.prerequisites.push_back(row[i]);
			}
		}
		courseList.push_back(course);
	}
	// Validate that all prerequisites exist in the course list
	if (!validPrerequisites(courseList)) {
		throw runtime_error("Course list could not be loaded due to invalid prerequisites.");
	}
	// Sort the course list alphanumerically by course number
	sort(courseList.begin(), courseList.end(), [](const Course& a, const Course& b) {
		return a.courseNumber < b.courseNumber;
		});
	// Swap the sorted course list with the member variable courses
	courses.swap(courseList);
	
}

// Function to print the list of courses
void coursesList::printCourseList(const vector<Course>& courses) {
	for (const Course& course : courses) {
		cout << "Course Number: " << course.courseNumber 
			 << ", Name: " << course.name
			 << ", Prerequisites: ";
		if (course.prerequisites.empty()) {
			cout << "None";
		}
		else {
			// Loop through the prerequisites and print them
			for (size_t i = 0; i < course.prerequisites.size(); ++i) {
				cout << course.prerequisites[i];
				// Print a comma if it's not the last prerequisite
				if (i + 1 < course.prerequisites.size()) {
					cout << ", ";
				}
			}
		}
		cout << endl;
	}
}

// Function to search for a course by course number
Course coursesList::searchCourse(const vector<Course>& courses, const string& courseNumber) {
	for (const Course& course : courses) {
		if (course.courseNumber == courseNumber) {
			return course;
		}
	}
	throw runtime_error("Error: Course " + courseNumber + " not found.");
}

//============================================================================
// END Public Member Function Definitions
//============================================================================

int main()
{
	coursesList courseList;
	string fileName;
	string courseNumber;
	ifstream file;
	int choice = 0;
	// Main menu loop
	while (choice != 9) {
		courseList.printProgramHeader();
		cout << "Menu:" << endl;
		cout << "   1. Load courses from file" << endl;
		// Only show options 2 and 3 if courses have been loaded
		if (!courseList.empty()) {
			cout << "   2. Print alphanumeric list of courses" << endl;
			cout << "   3. Search for a course" << endl;
		}
		cout << "   9. Exit program" << endl << endl;
		// Check if the input is not an integer
		if (!(cin >> choice)) {
			if (cin.eof() || cin.bad()) {
				break;
			}
			// Clear the error state & input buffer
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Error: Invalid choice. Please enter a number." << endl;
			continue;
		}
		// Clear the input buffer after reading the integer
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		// Validate the user's choice input
		if (choice != 1 && choice != 9) {
			if (choice == 2 || choice == 3) {
				if (courseList.empty()) {
					cout << "Error: No courses loaded. Please load courses from a file first." << endl;
					continue;
				}
			} else {
				cout << "Error: Invalid choice. Please enter a valid option." << endl;
			}
		}
		// Switch statement to handle the user's choice
		switch (choice) {
		
		// Case 1: Load courses from file
		case 1:
			fileName = courseList.loadDefaultFile();
			if (!cin) {
				return 0;
			}
			courseList.setFileName(fileName);
			if (!cin) {
				return 0;
			}
			cout << "File name set to: " << courseList.getFileName() << endl << endl;
			try {
				file = courseList.openFile(fileName);
				courseList.parseCSV(file);
			}
			catch (const runtime_error& error) {
				cout << error.what() << endl << endl;
			}
			break;
		
		// Case 2: Print alphanumeric list of courses
		case 2:
			courseList.printCourseList(courseList.getCourses());
			break;
		
		// Case 3: Print course information for a specific course
		case 3:
			cout << "Enter the course number to search for: ";
			getline(cin, courseNumber);
			// Try to search for the course and print its information, handling any errors if the course is not found
			try {
				const vector<Course>& courses = courseList.getCourses();
				Course searchedCourse = courseList.searchCourse(courses, courseNumber);
				cout << searchedCourse.courseNumber
					 << ": " << searchedCourse.name
					 << "; Prerequisites--";
				if (searchedCourse.prerequisites.empty()) {
					cout << "None";
				}
				else {
					// Loop through the prerequisites and print the course number and name of each
					for (size_t i = 0; i < searchedCourse.prerequisites.size(); ++i) {
						const string& prerequisiteCourseNumber = searchedCourse.prerequisites[i];
						const Course prerequisite = courseList.searchCourse(courses, prerequisiteCourseNumber);
						cout << prerequisite.courseNumber << ": " << prerequisite.name;
						if (i + 1 < searchedCourse.prerequisites.size()) {
							cout << ", ";
						}
					}
				}
				cout << endl;
			}
			catch (const runtime_error& error) {
				cout << error.what() << endl;
			}
			cout << endl;
			break;
		
		// Case 9: Exit the program
		case 9:
			cout << "Thank you for using the course planner. Goodbye!" << endl;
			break;
		}
	}
	return 0;
}

