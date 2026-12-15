# Course Scheduling Algorithms

## Team Members

- Fatima Atamlhe
- Ahrar Assleh
- Elanit Warsulkar

## Project Description

This project was developed as part of Algorithms Assignment 1.

The purpose of this project is to solve three course scheduling
optimization problems using C++, Merge Sort, Greedy Algorithms,
Dynamic Programming, and Exhaustive Search.

Each course contains a unique identifier, a start time,
a finish time, and the number of enrollments.

Courses that start exactly when another course finishes
can be scheduled in the same classroom.

## Algorithms

### 1. COUNT - Maximum Number of Courses

The objective is to select the maximum number of
non-overlapping courses in a single classroom.

The algorithm sorts courses by finish time using Merge Sort
and selects the earliest finishing compatible course.

- Algorithm: Greedy
- Time Complexity: O(n log n)
- Space Complexity: O(n)

### 2. ROOMS - Minimum Number of Classrooms

The objective is to schedule all courses using the minimum
possible number of classrooms.

Courses are sorted by start time using Merge Sort.

For each course, the algorithm searches for the available
classroom with the earliest finish time.

If several classrooms have the same finish time,
the classroom with the smallest number is selected.

If no classroom is available, a new classroom is opened.

- Algorithm: Greedy
- Time Complexity: O(n²)
- Space Complexity: O(n)

### 3. ENROLLMENTS - Maximum Total Enrollments

The objective is to maximize the total number of enrollments
in a single classroom without overlapping courses.

The algorithm uses Dynamic Programming and backward search
to find the previous compatible course.

For each course, the algorithm compares two possibilities:

- Including the current course.
- Excluding the current course.

The optimal list of courses is reconstructed from the DP table.

When both alternatives have the same optimal value,
the current course is excluded.

- Algorithm: Dynamic Programming
- Time Complexity: O(n²)
- Space Complexity: O(n)

## Sorting Rules

For COUNT and ENROLLMENTS:

1. Finish time in ascending order.
2. Start time in ascending order.
3. Course identifier in lexicographical ascending order.

For ROOMS:

1. Start time in ascending order.
2. Finish time in ascending order.
3. Course identifier in lexicographical ascending order.

Both sorting orders are implemented using a custom
recursive Merge Sort algorithm.

## Project Files

| File | Description |
|------|-------------|
| Course.h | Defines the Course structure |
| Algorithms.h | Contains function declarations |
| Algorithms.cpp | Implements sorting, scheduling algorithms and exhaustive search |
| main.cpp | Handles input, execution and output |
| tests.cpp | Contains automated tests |
| doctest.h | Single-header testing framework |
| README.md | Project documentation |
| testdata/ | Input files and expected output files |

## Development Environment

- Programming Language: C++
- Operating System: Ubuntu (WSL)
- IDE: Visual Studio Code
- Compiler: g++ 15.2.0
- Testing Framework: doctest 2.5.0

## Dependencies

The project requires a C++ compiler.

The doctest testing framework is included in the repository
as a single-header file named doctest.h.

No additional installation of doctest is required.

Official doctest repository:

https://github.com/doctest/doctest

## Compilation

Open a terminal inside the project directory.

### Compile the main program

```bash
g++ -Wall -Wextra main.cpp Algorithms.cpp -o courses
```

### Compile the automated tests

```bash
g++ -Wall -Wextra tests.cpp Algorithms.cpp -o tests
```

## Running the Program

Run the program using the sample input:

```bash
./courses < testdata/sample.in
```

Save the output to a file:

```bash
./courses < testdata/sample.in > result.txt
```

## Input Format

The first line contains the number of courses.

Each following line contains:

```text
CourseID StartTime FinishTime Enrollments
```

Start and finish times are represented in minutes
from the beginning of the day.

## Example Input

```text
3
Algorithms 540 600 4
Databases 600 660 4
Operating_Systems 540 660 11
```

## Example Output

```text
COUNT
2 8
Algorithms 540 600 4
Databases 600 660 4
ROOMS
2
1 Algorithms 540 600 4
1 Databases 600 660 4
2 Operating_Systems 540 660 11
ENROLLMENTS
1 11
Operating_Systems 540 660 11
```

## Automated Testing

Run the automated tests using:

```bash
./tests
```

The automated tests cover:

- Empty input.
- A single course.
- Assignment examples.
- Identical course times.
- Equal start times.
- Equal finish times.
- Touching endpoints.
- Completely overlapping courses.
- Unsorted input.
- Different optimization objectives.
- Dynamic Programming tie-breaking.
- Classroom reuse.
- Opening new classrooms.
- Previous compatible course detection.
- Classroom number tie-breaking.
- Large enrollment values.
- Randomized small inputs.
- Randomized large inputs.
- Course validity and record preservation.

## Exhaustive Search

Three independent exhaustive search functions are implemented:

- optimalCountExhaustive
- minClassroomsExhaustive
- optimalEnrollmentsExhaustive

Exhaustive search is used only for inputs containing
at most five courses.

The results of the scheduling algorithms are compared
with the optimal values obtained by exhaustive search.

For larger inputs, solution validity and scheduling
constraints are checked without exhaustive search.

## Randomized Tests

### Small Inputs

- Random seed: 2026
- Number of generated inputs: 600
- Number of courses: 0 to 5
- Start times: 0 to 100
- Course duration: 1 to 30
- Enrollments: 1 to 100

### Large Inputs

- Random seed: 2027
- Number of generated inputs: 20
- Number of courses per input: 50
- Start times: 0 to 1000
- Course duration: 1 to 120
- Enrollments: 1 to 500

Fixed random seeds are used to reproduce the tests.

## Test Results

| Category | Result |
|----------|--------|
| Test cases | 18 |
| Passed test cases | 18 |
| Failed test cases | 0 |
| Skipped test cases | 0 |
| Assertions | 4472 |
| Passed assertions | 4472 |
| Failed assertions | 0 |
| Status | SUCCESS |

## Input and Output Test Files

| Input File | Expected Output File | Description |
|------------|----------------------|-------------|
| sample.in | sample.out | Assignment example |
| empty.in | empty.out | Empty input |
| ties.in | ties.out | Equal times and enrollments |
| predecessor.in | predecessor.out | Previous compatible course counterexample |

## Verify Expected Outputs

Run the following commands from the project directory:

```bash
for name in sample empty ties predecessor; do
    if ./courses < testdata/$name.in | diff -u testdata/$name.out -; then
        echo "$name PASSED"
    else
        echo "$name FAILED"
    fi
done
```

### Verification Results

```text
sample PASSED
empty PASSED
ties PASSED
predecessor PASSED
```

All automated tests and expected output comparisons
passed successfully.
