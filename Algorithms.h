#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Course.h"
#include <vector>
#include <cstddef>

// Merge Sort
void mergeSort(std::vector<Course>& courses);

// Question 1 - Maximum number of courses
std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses);

// Question 2 - Minimum number of classrooms
std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses);

// Question 3 - Maximum enrollments
std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses);

// Exhaustive search for maximum course count
std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses);

// Exhaustive search for minimum classrooms
std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses);

// Exhaustive search for maximum enrollments
long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses);

#endif