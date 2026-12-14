#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"

#include <algorithm>
#include <random>
#include <set>
#include <string>
#include <vector>
#include <map>
#include <fstream>

using namespace std;

// Calculate total enrollments
long long totalEnrollments(const vector<Course>& courses) {

    long long total = 0;

    for (const Course& c : courses) {
        total += c.enrollments;
    }

    return total;
}

// Check that two course records are identical
bool sameCourse(const Course& a, const Course& b) {

    return a.id == b.id &&
           a.start == b.start &&
           a.finish == b.finish &&
           a.enrollments == b.enrollments;
}

// Check the validity of selected courses
bool validSelection(const vector<Course>& selected,
                    const vector<Course>& original) {

    set<string> ids;

    for (size_t i = 0; i < selected.size(); i++) {

        if (!ids.insert(selected[i].id).second) {
            return false;
        }

        bool found = false;

        for (const Course& c : original) {

            if (sameCourse(selected[i], c)) {
                found = true;
                break;
            }
        }

        if (!found) {
            return false;
        }

        if (i > 0 &&
            selected[i - 1].finish > selected[i].start) {
            return false;
        }
    }

    return true;
}

// Check the validity of classroom allocation
bool validRooms(const vector<vector<Course>>& rooms,
                const vector<Course>& original) {

    set<string> ids;

    for (const auto& room : rooms) {

        if (room.empty()) {
            return false;
        }

        if (!validSelection(room, original)) {
            return false;
        }

        for (const Course& c : room) {

            if (!ids.insert(c.id).second) {
                return false;
            }
        }
    }

    return ids.size() == original.size();
}

// Check sorting order and preserved records
bool validSorting(const vector<Course>& sorted,
                  const vector<Course>& original) {

    if (sorted.size() != original.size()) {
        return false;
    }

    set<string> ids;

    for (size_t i = 0; i < sorted.size(); i++) {

        if (!ids.insert(sorted[i].id).second) {
            return false;
        }

        bool found = false;

        for (const Course& c : original) {

            if (sameCourse(sorted[i], c)) {
                found = true;
                break;
            }
        }

        if (!found) {
            return false;
        }

        if (i > 0) {

            const Course& a = sorted[i - 1];
            const Course& b = sorted[i];

            if (a.finish > b.finish) {
                return false;
            }

            if (a.finish == b.finish &&
                a.start > b.start) {
                return false;
            }

            if (a.finish == b.finish &&
                a.start == b.start &&
                a.id > b.id) {
                return false;
            }
        }
    }

    return true;
}

// Run all algorithms and verify their results
void verifyAlgorithms(const vector<Course>& courses) {

    vector<Course> sorted = courses;

    mergeSort(sorted);

    CHECK(validSorting(sorted, courses));

    vector<Course> countResult =
        selectCourses(sorted);

    vector<vector<Course>> rooms =
        allocateClassrooms(courses);

    vector<Course> dpResult =
        selectCoursesDP(sorted);

    CHECK(validSelection(countResult, courses));

    CHECK(validSelection(dpResult, courses));

    CHECK(validRooms(rooms, courses));

    // Exhaustive search is limited to five courses
    if (courses.size() <= 5) {

        CHECK(countResult.size() ==
              optimalCountExhaustive(courses));

        CHECK(rooms.size() ==
              minClassroomsExhaustive(courses));

        CHECK(totalEnrollments(dpResult) ==
              optimalEnrollmentsExhaustive(courses));
    }
}

// Test 1 - Empty input
TEST_CASE("Empty input") {

    vector<Course> courses;

    verifyAlgorithms(courses);

    CHECK(selectCourses(courses).empty());

    CHECK(allocateClassrooms(courses).empty());

    CHECK(selectCoursesDP(courses).empty());

    CHECK(optimalCountExhaustive(courses) == 0);

    CHECK(minClassroomsExhaustive(courses) == 0);

    CHECK(optimalEnrollmentsExhaustive(courses) == 0);
}

// Test 2 - Single course
TEST_CASE("Single course") {

    vector<Course> courses = {
        {"Algorithms", 540, 600, 30}
    };

    verifyAlgorithms(courses);

    CHECK(selectCourses(courses).size() == 1);

    CHECK(allocateClassrooms(courses).size() == 1);

    CHECK(totalEnrollments(selectCoursesDP(courses)) == 30);
}

// Test 3 - Assignment example
TEST_CASE("Assignment example") {

    vector<Course> courses = {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };

    verifyAlgorithms(courses);

    vector<Course> sorted = courses;

    mergeSort(sorted);

    auto count = selectCourses(sorted);
    auto rooms = allocateClassrooms(courses);
    auto dp = selectCoursesDP(sorted);

    REQUIRE(count.size() == 2);

    CHECK(count[0].id == "Algorithms");
    CHECK(count[1].id == "Databases");

    CHECK(totalEnrollments(count) == 8);

    REQUIRE(rooms.size() == 2);

    REQUIRE(rooms[0].size() == 2);
    REQUIRE(rooms[1].size() == 1);

    CHECK(rooms[0][0].id == "Algorithms");
    CHECK(rooms[0][1].id == "Databases");
    CHECK(rooms[1][0].id == "Operating_Systems");

    REQUIRE(dp.size() == 1);

    CHECK(dp[0].id == "Operating_Systems");

    CHECK(totalEnrollments(dp) == 11);
}

// Test 4 - Identical times and enrollment values
TEST_CASE("Identical times and enrollments") {

    vector<Course> courses = {
        {"Databases", 540, 600, 5},
        {"Algorithms", 540, 600, 5},
        {"Operating_Systems", 600, 660, 2}
    };

    verifyAlgorithms(courses);

    mergeSort(courses);

    auto count = selectCourses(courses);
    auto dp = selectCoursesDP(courses);
    auto rooms = allocateClassrooms(courses);

    REQUIRE(count.size() == 2);
    REQUIRE(dp.size() == 2);
    REQUIRE(rooms.size() == 2);

    CHECK(count[0].id == "Algorithms");
    CHECK(count[1].id == "Operating_Systems");

    CHECK(dp[0].id == "Algorithms");
    CHECK(dp[1].id == "Operating_Systems");

    CHECK(totalEnrollments(dp) == 7);

    REQUIRE(rooms[0].size() == 2);
    REQUIRE(rooms[1].size() == 1);

    CHECK(rooms[0][0].id == "Algorithms");
    CHECK(rooms[0][1].id == "Operating_Systems");
    CHECK(rooms[1][0].id == "Databases");
}

// Test 5 - Touching endpoints
TEST_CASE("Touching endpoints") {

    vector<Course> courses = {
        {"A", 0, 10, 5},
        {"B", 10, 20, 7},
        {"C", 20, 30, 9}
    };

    verifyAlgorithms(courses);

    CHECK(selectCourses(courses).size() == 3);

    CHECK(allocateClassrooms(courses).size() == 1);

    CHECK(totalEnrollments(selectCoursesDP(courses)) == 21);
}

// Test 6 - All courses overlap
TEST_CASE("All courses overlap") {

    vector<Course> courses = {
        {"A", 10, 50, 5},
        {"B", 20, 60, 8},
        {"C", 30, 70, 20},
        {"D", 40, 80, 10}
    };

    verifyAlgorithms(courses);

    CHECK(selectCourses(courses).size() == 1);

    CHECK(allocateClassrooms(courses).size() == 4);

    CHECK(totalEnrollments(selectCoursesDP(courses)) == 20);
}

// Test 7 - Equal start times
TEST_CASE("Equal start times") {

    vector<Course> courses = {
        {"A", 10, 50, 10},
        {"B", 10, 30, 20},
        {"C", 10, 40, 15}
    };

    verifyAlgorithms(courses);

    auto rooms = allocateClassrooms(courses);

    REQUIRE(rooms.size() == 3);

    REQUIRE(rooms[0].size() == 1);
    REQUIRE(rooms[1].size() == 1);
    REQUIRE(rooms[2].size() == 1);

    CHECK(rooms[0][0].id == "B");
    CHECK(rooms[1][0].id == "C");
    CHECK(rooms[2][0].id == "A");
}

// Test 8 - Equal finish times
TEST_CASE("Equal finish times") {

    vector<Course> courses = {
        {"A", 30, 60, 5},
        {"B", 10, 60, 10},
        {"C", 20, 60, 15}
    };

    verifyAlgorithms(courses);

    mergeSort(courses);

    REQUIRE(courses.size() == 3);

    CHECK(courses[0].id == "B");
    CHECK(courses[1].id == "C");
    CHECK(courses[2].id == "A");
}

// Test 9 - Unsorted input
TEST_CASE("Unsorted input") {

    vector<Course> courses = {
        {"C", 30, 40, 8},
        {"A", 0, 10, 5},
        {"D", 40, 50, 9},
        {"B", 10, 30, 7}
    };

    verifyAlgorithms(courses);

    mergeSort(courses);

    REQUIRE(courses.size() == 4);

    CHECK(courses[0].id == "A");
    CHECK(courses[1].id == "B");
    CHECK(courses[2].id == "C");
    CHECK(courses[3].id == "D");
}

// Test 10 - COUNT differs from ENROLLMENTS
TEST_CASE("Different optimization objectives") {

    vector<Course> courses = {
        {"A", 0, 10, 3},
        {"B", 10, 20, 3},
        {"C", 0, 20, 50}
    };

    verifyAlgorithms(courses);

    mergeSort(courses);

    auto count = selectCourses(courses);
    auto dp = selectCoursesDP(courses);

    REQUIRE(count.size() == 2);
    REQUIRE(dp.size() == 1);

    CHECK(totalEnrollments(count) == 6);
    CHECK(totalEnrollments(dp) == 50);

    CHECK(dp[0].id == "C");
}

// Test 11 - DP tie-breaking rule
TEST_CASE("DP excludes current course on a tie") {

    vector<Course> courses = {
        {"A", 0, 10, 5},
        {"B", 10, 20, 5},
        {"C", 0, 20, 10}
    };

    verifyAlgorithms(courses);

    mergeSort(courses);

    auto dp = selectCoursesDP(courses);

    REQUIRE(dp.size() == 1);

    CHECK(dp[0].id == "C");

    CHECK(totalEnrollments(dp) == 10);
}

// Test 12 - Reuse the earliest available classroom
TEST_CASE("Reuse earliest available classroom") {

    vector<Course> courses = {
        {"A", 0, 30, 5},
        {"B", 5, 20, 10},
        {"C", 40, 50, 15}
    };

    verifyAlgorithms(courses);

    auto rooms = allocateClassrooms(courses);

    REQUIRE(rooms.size() == 2);

    REQUIRE(rooms[1].size() == 2);

    CHECK(rooms[1][0].id == "B");
    CHECK(rooms[1][1].id == "C");
}

// Test 13 - Open a new classroom
TEST_CASE("Open a new classroom") {

    vector<Course> courses = {
        {"A", 0, 30, 5},
        {"B", 10, 40, 10},
        {"C", 20, 50, 15}
    };

    verifyAlgorithms(courses);

    CHECK(allocateClassrooms(courses).size() == 3);
}

// Test 14 - Required counterexample for p(j)
TEST_CASE("Nonadjacent compatible predecessor") {

    vector<Course> courses = {
        {"A", 0, 20, 8},
        {"B", 10, 40, 10},
        {"C", 30, 50, 9}
    };

    verifyAlgorithms(courses);

    mergeSort(courses);

    auto dp = selectCoursesDP(courses);

    REQUIRE(dp.size() == 2);

    CHECK(dp[0].id == "A");
    CHECK(dp[1].id == "C");

    CHECK(totalEnrollments(dp) == 17);

    CHECK(optimalEnrollmentsExhaustive(courses) == 17);
}

// Test 15 - Classroom number tie-breaking
TEST_CASE("Choose smallest classroom number on a tie") {

    vector<Course> courses = {
        {"A", 0, 20, 5},
        {"B", 5, 20, 10},
        {"C", 20, 30, 15}
    };

    verifyAlgorithms(courses);

    auto rooms = allocateClassrooms(courses);

    REQUIRE(rooms.size() == 2);

    REQUIRE(rooms[0].size() == 2);

    CHECK(rooms[0][0].id == "A");
    CHECK(rooms[0][1].id == "C");
}

// Test 16 - Large enrollment values
TEST_CASE("Large enrollment values") {

    vector<Course> courses = {
        {"A", 0, 10, 3000000000LL},
        {"B", 10, 20, 4000000000LL},
        {"C", 20, 30, 5000000000LL}
    };

    verifyAlgorithms(courses);

    auto dp = selectCoursesDP(courses);

    CHECK(totalEnrollments(dp) == 12000000000LL);
}

// Test 17 - Randomized exhaustive comparisons
TEST_CASE("Randomized small inputs") {

    mt19937 generator(2026);

    uniform_int_distribution<int> startDist(0, 100);

    uniform_int_distribution<int> durationDist(1, 30);

    uniform_int_distribution<int> enrollmentDist(1, 100);

    for (int n = 0; n <= 5; n++) {

        for (int test = 0; test < 100; test++) {

            vector<Course> courses;

            for (int i = 0; i < n; i++) {

                int start = startDist(generator);

                int finish =
                    start + durationDist(generator);

                long long enrollments =
                    enrollmentDist(generator);

                courses.push_back({
                    "Course_" + to_string(i),
                    start,
                    finish,
                    enrollments
                });
            }

            CAPTURE(n);
            CAPTURE(test);

            verifyAlgorithms(courses);
        }
    }
}

// Test 18 - Large inputs without exhaustive search
TEST_CASE("Large randomized inputs") {

    mt19937 generator(2027);

    uniform_int_distribution<int> startDist(0, 1000);

    uniform_int_distribution<int> durationDist(1, 120);

    uniform_int_distribution<int> enrollmentDist(1, 500);

    for (int test = 0; test < 20; test++) {

        vector<Course> courses;

        for (int i = 0; i < 50; i++) {

            int start = startDist(generator);

            int finish =
                start + durationDist(generator);

            long long enrollments =
                enrollmentDist(generator);

            courses.push_back({
                "Course_" + to_string(i),
                start,
                finish,
                enrollments
            });
        }

        CAPTURE(test);

        verifyAlgorithms(courses);
    }
}