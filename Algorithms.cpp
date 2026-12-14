#include "Algorithms.h"
#include <algorithm>

using namespace std;

// Compare two courses according to the required order
bool compareCourses(const Course& a, const Course& b,
                    bool byStart) {

    if (byStart) {

        if (a.start != b.start)
            return a.start < b.start;

        if (a.finish != b.finish)
            return a.finish < b.finish;

    } else {

        if (a.finish != b.finish)
            return a.finish < b.finish;

        if (a.start != b.start)
            return a.start < b.start;
    }

    return a.id < b.id;
}
// Merge two sorted parts
void mergeCourses(vector<Course>& courses,
                  vector<Course>& temp,
                  size_t left,
                  size_t mid,
                  size_t right,
                  bool byStart) {

    size_t i = left;
    size_t j = mid;
    size_t k = left;

    while (i < mid && j < right) {

        if (compareCourses(courses[i], courses[j], byStart)) {
            temp[k++] = courses[i++];
        } else {
            temp[k++] = courses[j++];
        }
    }

    while (i < mid) {
        temp[k++] = courses[i++];
    }

    while (j < right) {
        temp[k++] = courses[j++];
    }

    for (size_t index = left; index < right; index++) {
        courses[index] = temp[index];
    }
}
// Recursive Merge Sort
void mergeSortHelper(vector<Course>& courses,
                     vector<Course>& temp,
                     size_t left,
                     size_t right,
                     bool byStart) {

    // Base case
    if (right - left <= 1) {
        return;
    }

    size_t mid = left + (right - left) / 2;

    // Sort the left half
    mergeSortHelper(courses, temp, left, mid, byStart);

    // Sort the right half
    mergeSortHelper(courses, temp, mid, right, byStart);

    // Merge both sorted halves
    mergeCourses(courses, temp, left, mid, right, byStart);
}
// Sort courses by finish time
void mergeSort(vector<Course>& courses) {

    vector<Course> temp(courses.size());

    mergeSortHelper(courses, temp, 0, courses.size(), false);
}
// Question 1 - Maximum number of courses in one classroom
vector<Course> selectCourses(
    const vector<Course>& sortedCourses) {

    vector<Course> selected;

    for (const Course& course : sortedCourses) {

        if (selected.empty() ||
            course.start >= selected.back().finish) {

            selected.push_back(course);
        }
    }

    return selected;
}
// Question 2 - Minimum number of classrooms
vector<vector<Course>> allocateClassrooms(
    const vector<Course>& courses) {

    vector<Course> sortedCourses = courses;

    vector<Course> temp(sortedCourses.size());

    // Sort by start time
    mergeSortHelper(sortedCourses, temp, 0,
                    sortedCourses.size(), true);

    vector<vector<Course>> rooms;

    for (const Course& course : sortedCourses) {

        size_t bestRoom = rooms.size();

        // Search for the earliest available classroom
        for (size_t i = 0; i < rooms.size(); i++) {

            if (rooms[i].back().finish <= course.start) {

                if (bestRoom == rooms.size() ||
                    rooms[i].back().finish <
                    rooms[bestRoom].back().finish) {

                    bestRoom = i;
                }
            }
        }

        // Open a new classroom if necessary
        if (bestRoom == rooms.size()) {

            rooms.push_back({course});

        } else {

            rooms[bestRoom].push_back(course);
        }
    }

    return rooms;
}
// Question 3 - Maximum total enrollments
vector<Course> selectCoursesDP(
    const vector<Course>& sortedCourses) {

    size_t n = sortedCourses.size();

    // DP table
    vector<long long> dp(n + 1, 0);

    // Previous compatible course
    vector<size_t> previous(n, 0);

    // Find compatible courses using backward search
    for (size_t j = 0; j < n; j++) {

        size_t i = j;

        while (i > 0 &&
               sortedCourses[i - 1].finish >
               sortedCourses[j].start) {

            i--;
        }

        previous[j] = i;
    }

    // Fill the DP table
    for (size_t j = 1; j <= n; j++) {

        long long include =
            sortedCourses[j - 1].enrollments
            + dp[previous[j - 1]];

        long long exclude = dp[j - 1];

        dp[j] = max(include, exclude);
    }

    // Reconstruct the selected courses
    vector<Course> selected;

    size_t j = n;

    while (j > 0) {

        if (dp[j] == dp[j - 1]) {

            j--;

        } else {

            selected.push_back(sortedCourses[j - 1]);

            j = previous[j - 1];
        }
    }

    // Restore chronological order
    reverse(selected.begin(), selected.end());

    return selected;
}
// Check whether two courses overlap
bool isOverlapping(const Course& a, const Course& b) {

    return a.start < b.finish &&
           b.start < a.finish;
}

// Check whether a subset is valid
bool isValidSubset(const vector<Course>& courses,
                   unsigned int mask) {

    size_t n = courses.size();

    for (size_t i = 0; i < n; i++) {

        if (mask & (1u << i)) {

            for (size_t j = i + 1; j < n; j++) {

                if (mask & (1u << j)) {

                    if (isOverlapping(courses[i], courses[j])) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

// Exhaustive search for maximum course count
size_t optimalCountExhaustive(
    const vector<Course>& courses) {

    size_t n = courses.size();
    size_t bestCount = 0;

    for (unsigned int mask = 0;
         mask < (1u << n); mask++) {

        if (isValidSubset(courses, mask)) {

            size_t count = 0;

            for (size_t i = 0; i < n; i++) {

                if (mask & (1u << i)) {
                    count++;
                }
            }

            bestCount = max(bestCount, count);
        }
    }

    return bestCount;
}

// Exhaustive search for maximum enrollments
long long optimalEnrollmentsExhaustive(
    const vector<Course>& courses) {

    size_t n = courses.size();
    long long bestTotal = 0;

    for (unsigned int mask = 0;
         mask < (1u << n); mask++) {

        if (isValidSubset(courses, mask)) {

            long long total = 0;

            for (size_t i = 0; i < n; i++) {

                if (mask & (1u << i)) {
                    total += courses[i].enrollments;
                }
            }

            bestTotal = max(bestTotal, total);
        }
    }

    return bestTotal;
}

// Try all possible valid classroom assignments
void classroomHelper(
    const vector<Course>& courses,
    size_t index,
    vector<vector<Course>>& rooms,
    size_t& best) {

    // All courses have been assigned
    if (index == courses.size()) {

        best = min(best, rooms.size());
        return;
    }

    // Try existing classrooms
    for (size_t i = 0; i < rooms.size(); i++) {

        bool valid = true;

        for (const Course& c : rooms[i]) {

            if (isOverlapping(c, courses[index])) {

                valid = false;
                break;
            }
        }

        if (valid) {

            rooms[i].push_back(courses[index]);

            classroomHelper(courses, index + 1,
                            rooms, best);

            rooms[i].pop_back();
        }
    }

    // Try opening a new classroom
    rooms.push_back({courses[index]});

    classroomHelper(courses, index + 1,
                    rooms, best);

    rooms.pop_back();
}

// Exhaustive search for minimum classrooms
size_t minClassroomsExhaustive(
    const vector<Course>& courses) {

    vector<vector<Course>> rooms;

    size_t best = courses.size();

    classroomHelper(courses, 0, rooms, best);

    return best;
}