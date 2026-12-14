#include <iostream>
#include <vector>
#include <string>
#include "Algorithms.h"

using namespace std;

// Calculate total enrollments
long long calculateTotalEnrollments(
    const vector<Course>& courses) {

    long long total = 0;

    for (const Course& course : courses) {
        total += course.enrollments;
    }

    return total;
}

// Print course information
void printCourse(const Course& course) {

    cout << course.id << " "
         << course.start << " "
         << course.finish << " "
         << course.enrollments << "\n";
}

int main() {

    size_t n;

    // Read number of courses
    cin >> n;

    vector<Course> courses(n);

    // Read course information
    for (size_t i = 0; i < n; i++) {

        cin >> courses[i].id
            >> courses[i].start
            >> courses[i].finish
            >> courses[i].enrollments;
    }

    // Create a copy and sort by finish time
    vector<Course> sortedCourses = courses;

    mergeSort(sortedCourses);

    // Question 1 - Maximum number of courses
    vector<Course> selectedCourses =
        selectCourses(sortedCourses);

    // Question 2 - Minimum number of classrooms
    vector<vector<Course>> rooms =
        allocateClassrooms(courses);

    // Question 3 - Maximum total enrollments
    vector<Course> selectedCoursesDP =
        selectCoursesDP(sortedCourses);

    // Print COUNT results
    cout << "COUNT\n";

    cout << selectedCourses.size() << " "
         << calculateTotalEnrollments(selectedCourses)
         << "\n";

    for (const Course& course : selectedCourses) {
        printCourse(course);
    }

    // Print ROOMS results
    cout << "ROOMS\n";

    cout << rooms.size() << "\n";

    for (size_t i = 0; i < rooms.size(); i++) {

        for (const Course& course : rooms[i]) {

            cout << i + 1 << " ";

            printCourse(course);
        }
    }

    // Print ENROLLMENTS results
    cout << "ENROLLMENTS\n";

    cout << selectedCoursesDP.size() << " "
         << calculateTotalEnrollments(selectedCoursesDP)
         << "\n";

    for (const Course& course : selectedCoursesDP) {
        printCourse(course);
    }

    return 0;
}