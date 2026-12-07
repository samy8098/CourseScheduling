
# Course Scheduling - Algorithms Assignment 1

## Team Members

- Samy Mansour
- Ameen Abd Alkader
- Moamen Rayan

## Project Description

This project solves three course scheduling problems
using algorithms implemented in C++.

Each course contains:
- Course ID
- Start time
- Finish time
- Number of enrollments

All times are represented in minutes.

## Problems

### 1. COUNT

Select the maximum number of non-overlapping
courses that can fit into one classroom.

Algorithm: Greedy
Sorting: Merge Sort by finish time
Time complexity: O(n log n)

### 2. ROOMS

Assign all courses to the minimum number
of classrooms without time conflicts.

Algorithm: Greedy
Sorting: Merge Sort by start time
Time complexity: O(n^2)

### 3. ENROLLMENTS

Select non-overlapping courses that maximize
the total number of enrollments.

Algorithm: Dynamic Programming
Time complexity: O(n^2)

## Project Files

- Course.h: Course data structure
- Algorithms.h: Function declarations
- Algorithms.cpp: Algorithm implementations
- main.cpp: Main application
- tests.cpp: Automated tests
- doctest.h: Testing framework
- testdata/: Input and expected output files

## Building the Project

Open CourseScheduling.slnx in Visual Studio.

Build the solution using Ctrl + Shift + B.

## Running the Program

Set CourseScheduling as the startup project.

Press Ctrl + F5.

Enter the number of courses followed by
the course information.

Example input:

3
Algorithms 540 600 4
Databases 600 660 4
Operating_Systems 540 660 11

## Running Automated Tests

Set CourseSchedulingTests as the startup project.

Press Ctrl + F5.

The tests use the doctest framework.

## Test Coverage

Tests include:
- Sample input
- Empty input
- Single course
- Equal times
- Touching endpoints
- Overlapping courses
- Classroom reuse
- Dynamic Programming compatibility
- Random small inputs
- Exhaustive Search comparisons
- Course data preservation

## Exhaustive Search

The project includes three independent
exhaustive verification functions:

- optimalCountExhaustive
- minClassroomsExhaustive
- optimalEnrollmentsExhaustive

These are intended for small inputs
containing at most 5 courses.

## Test Data

The testdata directory contains:

- sample.in / sample.out
- empty.in / empty.out
- ties.in / ties.out

## Output

The program prints three sections:

COUNT
ROOMS
ENROLLMENTS

Each section contains the corresponding
scheduling result.
