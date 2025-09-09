#include <iostream>
#include <vector>
#include <iomanip>    
using namespace std;

class Course {
private:
    string courseName;
    int totalMarks;
    int obtainedMarks;

public:
    Course(string name, int total, int obtained)
        : courseName(name), totalMarks(total), obtainedMarks(obtained) {}
    int getCredits() const { return totalMarks / 10; }   
    double getGradePoints() const { return (obtainedMarks / (double)totalMarks) * getCredits() * 4.0; }
    string getCourseName() const { return courseName; }
    int getTotalMarks() const { return totalMarks; }
    int getObtainedMarks() const { return obtainedMarks; }
};

class Student {
private:
    vector<Course> courses; 
    double previousCGPA;

public:
    Student(double cgpa) : previousCGPA(cgpa) {}
    void addCourse(const Course &course) {
        courses.push_back(course);
    }

    double calculateGPA() {
        double totalGradePoints = 0.0;
        int totalCredits = 0;

        for (const auto &course : courses) {
            totalGradePoints += course.getGradePoints();
            totalCredits += course.getCredits();
        }

        return (totalCredits > 0) ? (totalGradePoints / totalCredits) : 0.0;
    
    }

    double calculateCGPA() {
        double currentGPA = calculateGPA();
        return (previousCGPA + currentGPA) / 2.0; 
    }
    void displayCourses() {
        cout << "\nCourses Details:\n";
        cout << left << setw(20) << "Course Name" << setw(15) << "Total Marks" << setw(15) << "Obtained Marks" << endl;
        for (const auto &course : courses) {
            cout << left << setw(20) << course.getCourseName() << setw(15) << course.getTotalMarks() << setw(15) << course.getObtainedMarks() << endl;
        }
    }
};

int main() {
    double previousCGPA;

    cout << "Enter your previous CGPA: ";
    cin >> previousCGPA;

    if (previousCGPA < 0.0 || previousCGPA > 4.0) {
        cout << "Error: CGPA must be between 0.0 and 4.0.\n";
        return 1;
    }

    Student student(previousCGPA);
    int numCourses;

    cout << "Enter the number of courses: ";
    cin >> numCourses;

    if (numCourses <= 0 || numCourses > 10) {
        cout << "Error: Invalid number of courses\n";
        return 1;
    }

    for (int i = 0; i < numCourses; ++i) {
        string courseName;
        int totalMarks;
        int obtainedMarks;

        cout << "\nEnter details for course " << (i + 1) << ":\n";
        cout << "Course Name: ";
        cin.ignore(); 
        getline(cin, courseName);

        cout << "Total Marks: ";
        cin >> totalMarks;
        if (totalMarks <= 0 || totalMarks >= 100) {
            cout << "Error: Invalid number of marks\n";
            return 1;
        }

        cout << "Obtained Marks: ";
        cin >> obtainedMarks;
        if (obtainedMarks < 0 || obtainedMarks > totalMarks) {
            cout << "Error: Invalid obtained marks.\n";
            return 1;
        }
        student.addCourse(Course(courseName, totalMarks, obtainedMarks));
    }
    student.displayCourses();
    double gpa = student.calculateGPA();
    double cgpa = student.calculateCGPA();

    cout << fixed << setprecision(2);
    cout << "\nGPA for the current semester: " << gpa << endl;
    cout << "Cumulative CGPA: " << cgpa << endl;

    return 0;
}