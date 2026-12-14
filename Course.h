#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include <cstddef>

struct Course {
    std::string id;
    int start;
    int finish;
    long long enrollments;
};

#endif