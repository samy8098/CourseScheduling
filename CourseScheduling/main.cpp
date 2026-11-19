#include <iostream>
#include <vector>
#include "Algorithms.h"

int main() {
    int n;
    std::cin >> n;

    std::vector<Course> courses;

    for (int i = 0; i < n; i++) {
        Course c;

        std::cin >> c.id
            >> c.start
            >> c.finish
            >> c.enrollments;

        courses.push_back(c);
    }


    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected = selectCourses(sortedCourses);

    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);


    long long total = 0;

    for (const Course& c : selected) {
        total += c.enrollments;
    }

    std::cout << "COUNT\n";
    std::cout << selected.size() << " " << total << "\n";

    for (const Course& c : selected) {
        std::cout << c.id << " "
            << c.start << " "
            << c.finish << " "
            << c.enrollments << "\n";
    }

    std::cout << "ROOMS\n";
    std::cout << rooms.size() << "\n";

    for (std::size_t i = 0; i < rooms.size(); ++i) {
        for (const Course& c : rooms[i]) {
            std::cout << (i + 1) << " "
                << c.id << " "
                << c.start << " "
                << c.finish << " "
                << c.enrollments << "\n";
        }
    }

    std::vector<Course> bestEnrollments =
        selectCoursesDP(sortedCourses);

    long long enrollmentTotal = 0;

    for (const Course& c : bestEnrollments) {
        enrollmentTotal += c.enrollments;
    }

    std::cout << "ENROLLMENTS\n";
    std::cout << bestEnrollments.size() << " "
        << enrollmentTotal << "\n";

    for (const Course& c : bestEnrollments) {
        std::cout << c.id << " "
            << c.start << " "
            << c.finish << " "
            << c.enrollments << "\n";
    }

    return 0;
}