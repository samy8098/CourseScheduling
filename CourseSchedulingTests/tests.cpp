#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "../CourseScheduling/doctest.h"
#include "../CourseScheduling/Algorithms.h"
#include <random>
#include <set>

TEST_CASE("COUNT selects compatible courses") {

    std::vector<Course> courses = {
        { "Algorithms", 540, 600, 4 },
        { "Databases", 600, 660, 4 },
        { "Operating_Systems", 540, 660, 11 }
    };

    mergeSort(courses);

    std::vector<Course> selected = selectCourses(courses);

    REQUIRE(selected.size() == 2);
    CHECK(selected[0].id == "Algorithms");
    CHECK(selected[1].id == "Databases");
}


TEST_CASE("ROOMS allocates all courses") {

    std::vector<Course> courses = {
        { "Algorithms", 540, 600, 4 },
        { "Databases", 600, 660, 4 },
        { "Operating_Systems", 540, 660, 11 }
    };

    auto rooms = allocateClassrooms(courses);

    REQUIRE(rooms.size() == 2);

    CHECK(rooms[0].size() == 2);
    CHECK(rooms[1].size() == 1);

    REQUIRE(rooms[0].size() == 2);
    REQUIRE(rooms[1].size() == 1);

    CHECK(rooms[0][0].id == "Algorithms");
    CHECK(rooms[0][1].id == "Databases");
    CHECK(rooms[1][0].id == "Operating_Systems");
}


TEST_CASE("ENROLLMENTS maximizes total enrollments") {

    std::vector<Course> courses = {
        { "Algorithms", 540, 600, 4 },
        { "Databases", 600, 660, 4 },
        { "Operating_Systems", 540, 660, 11 }
    };

    mergeSort(courses);

    std::vector<Course> selected = selectCoursesDP(courses);

    REQUIRE(selected.size() == 1);

    CHECK(selected[0].id == "Operating_Systems");
    CHECK(selected[0].enrollments == 11);
}


TEST_CASE("COUNT matches exhaustive solution") {

    std::vector<Course> courses = {
        { "E", 660, 720, 5 },
        { "B", 550, 620, 8 },
        { "D", 615, 680, 6 },
        { "A", 540, 600, 4 },
        { "C", 600, 660, 7 }
    };

    std::size_t expected =
        optimalCountExhaustive(courses);

    mergeSort(courses);

    std::vector<Course> selected =
        selectCourses(courses);

    CHECK(expected == 3);
    CHECK(selected.size() == expected);
}


TEST_CASE("ENROLLMENTS matches exhaustive solution") {

    std::vector<Course> courses = {
        { "D", 690, 720, 3 },
        { "B", 570, 660, 1 },
        { "A", 540, 600, 6 },
        { "C", 600, 690, 10 }
    };

    long long expected =
        optimalEnrollmentsExhaustive(courses);

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected =
        selectCoursesDP(sortedCourses);

    long long actual = 0;

    for (const Course& c : selected) {
        actual += c.enrollments;
    }

    CHECK(expected == 19);
    CHECK(actual == expected);

    REQUIRE(selected.size() == 3);
    CHECK(selected[0].id == "A");
    CHECK(selected[1].id == "C");
    CHECK(selected[2].id == "D");
}


TEST_CASE("ROOMS matches exhaustive solution") {

    std::vector<Course> courses = {
        { "D", 610, 700, 4 },
        { "A", 540, 600, 2 },
        { "E", 660, 720, 3 },
        { "C", 600, 660, 5 },
        { "B", 550, 620, 7 }
    };

    std::size_t expected =
        minClassroomsExhaustive(courses);

    auto rooms = allocateClassrooms(courses);

    CHECK(expected == 3);
    CHECK(rooms.size() == expected);

    std::size_t totalCourses = 0;

    for (const auto& room : rooms) {
        CHECK_FALSE(room.empty());

        totalCourses += room.size();

        for (std::size_t i = 1; i < room.size(); ++i) {
            CHECK(room[i - 1].finish <= room[i].start);
        }
    }

    CHECK(totalCourses == courses.size());
}


TEST_CASE("Empty input returns empty results") {

    std::vector<Course> courses;

    mergeSort(courses);

    CHECK(selectCourses(courses).empty());
    CHECK(allocateClassrooms(courses).empty());
    CHECK(selectCoursesDP(courses).empty());

    CHECK(optimalCountExhaustive(courses) == 0);
    CHECK(minClassroomsExhaustive(courses) == 0);
    CHECK(optimalEnrollmentsExhaustive(courses) == 0);
}


TEST_CASE("Courses touching at endpoints") {

    std::vector<Course> courses = {
        { "B", 600, 660, 5 },
        { "A", 540, 600, 3 }
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    auto selected = selectCourses(sortedCourses);
    auto rooms = allocateClassrooms(courses);
    auto best = selectCoursesDP(sortedCourses);

    REQUIRE(selected.size() == 2);
    CHECK(selected[0].id == "A");
    CHECK(selected[1].id == "B");

    REQUIRE(rooms.size() == 1);
    CHECK(rooms[0].size() == 2);

    REQUIRE(best.size() == 2);

    CHECK(optimalCountExhaustive(courses) == 2);
    CHECK(minClassroomsExhaustive(courses) == 1);
    CHECK(optimalEnrollmentsExhaustive(courses) == 8);
}


TEST_CASE("All courses overlap") {

    std::vector<Course> courses = {
        { "D", 600, 680, 7 },
        { "A", 540, 660, 3 },
        { "C", 570, 700, 5 },
        { "B", 550, 630, 9 }
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    auto selected = selectCourses(sortedCourses);

    REQUIRE(selected.size() == 1);
    CHECK(selected[0].id == "B");

    auto rooms = allocateClassrooms(courses);

    REQUIRE(rooms.size() == 4);

    for (const auto& room : rooms) {
        CHECK(room.size() == 1);
    }

    auto best = selectCoursesDP(sortedCourses);

    REQUIRE(best.size() == 1);
    CHECK(best[0].id == "B");
    CHECK(best[0].enrollments == 9);

    CHECK(optimalCountExhaustive(courses) == 1);
    CHECK(minClassroomsExhaustive(courses) == 4);
    CHECK(optimalEnrollmentsExhaustive(courses) == 9);
}


TEST_CASE("Single course works correctly") {

    std::vector<Course> courses = {
        { "Algorithms", 540, 600, 15 }
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    auto selected = selectCourses(sortedCourses);
    auto rooms = allocateClassrooms(courses);
    auto best = selectCoursesDP(sortedCourses);

    REQUIRE(selected.size() == 1);
    CHECK(selected[0].id == "Algorithms");

    REQUIRE(rooms.size() == 1);
    CHECK(rooms[0].size() == 1);

    REQUIRE(best.size() == 1);
    CHECK(best[0].enrollments == 15);

    CHECK(optimalCountExhaustive(courses) == 1);
    CHECK(minClassroomsExhaustive(courses) == 1);
    CHECK(optimalEnrollmentsExhaustive(courses) == 15);
}


TEST_CASE("Courses with equal times and enrollments") {

    std::vector<Course> courses = {
        { "Databases", 540, 600, 5 },
        { "Algorithms", 540, 600, 5 },
        { "Operating_Systems", 600, 660, 2 }
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    REQUIRE(sortedCourses.size() == 3);
    CHECK(sortedCourses[0].id == "Algorithms");
    CHECK(sortedCourses[1].id == "Databases");

    auto selected = selectCourses(sortedCourses);

    REQUIRE(selected.size() == 2);
    CHECK(selected[0].id == "Algorithms");
    CHECK(selected[1].id == "Operating_Systems");

    auto rooms = allocateClassrooms(courses);

    REQUIRE(rooms.size() == 2);
    REQUIRE(rooms[0].size() == 2);
    CHECK(rooms[0][0].id == "Algorithms");
    CHECK(rooms[0][1].id == "Operating_Systems");

    auto best = selectCoursesDP(sortedCourses);

    REQUIRE(best.size() == 2);
    CHECK(best[0].id == "Algorithms");
    CHECK(best[1].id == "Operating_Systems");

    CHECK(optimalCountExhaustive(courses) == 2);
    CHECK(minClassroomsExhaustive(courses) == 2);
    CHECK(optimalEnrollmentsExhaustive(courses) == 7);
}


TEST_CASE("DP finds compatible course beyond previous one") {

    std::vector<Course> courses = {
        { "C", 600, 700, 10 },
        { "B", 550, 650, 1 },
        { "A", 540, 600, 8 }
    };

    mergeSort(courses);

    REQUIRE(courses.size() == 3);
    CHECK(courses[0].id == "A");
    CHECK(courses[1].id == "B");
    CHECK(courses[2].id == "C");

    auto selected = selectCoursesDP(courses);

    REQUIRE(selected.size() == 2);
    CHECK(selected[0].id == "A");
    CHECK(selected[1].id == "C");

    long long total = 0;

    for (const Course& c : selected) {
        total += c.enrollments;
    }

    CHECK(total == 18);
    CHECK(optimalEnrollmentsExhaustive(courses) == 18);
}


TEST_CASE("Random small inputs match exhaustive solutions") {

    std::mt19937 rng(20261119);

    std::uniform_int_distribution<int> countDist(0, 5);
    std::uniform_int_distribution<int> startDist(0, 20);
    std::uniform_int_distribution<int> durationDist(1, 8);
    std::uniform_int_distribution<int> weightDist(1, 20);

    for (int trial = 0; trial < 100; ++trial) {

        int n = countDist(rng);
        std::vector<Course> courses;

        for (int i = 0; i < n; ++i) {

            int start = 480 + 15 * startDist(rng);
            int finish = start + 15 * durationDist(rng);

            courses.push_back({
                "Course_" + std::to_string(i),
                start,
                finish,
                weightDist(rng)
                });
        }

        std::vector<Course> sortedCourses = courses;
        mergeSort(sortedCourses);

        auto selected = selectCourses(sortedCourses);
        auto rooms = allocateClassrooms(courses);
        auto best = selectCoursesDP(sortedCourses);

        CAPTURE(trial);

        CHECK(selected.size() ==
            optimalCountExhaustive(courses));

        CHECK(rooms.size() ==
            minClassroomsExhaustive(courses));

        long long total = 0;

        for (const Course& c : best) {
            total += c.enrollments;
        }

        CHECK(total ==
            optimalEnrollmentsExhaustive(courses));

        for (std::size_t i = 1; i < selected.size(); ++i) {
            CHECK(selected[i - 1].finish <= selected[i].start);
        }

        for (std::size_t i = 1; i < best.size(); ++i) {
            CHECK(best[i - 1].finish <= best[i].start);
        }

        std::size_t assigned = 0;

        for (const auto& room : rooms) {
            CHECK_FALSE(room.empty());
            assigned += room.size();

            for (std::size_t i = 1; i < room.size(); ++i) {
                CHECK(room[i - 1].finish <= room[i].start);
            }
        }

        CHECK(assigned == courses.size());
    }
}


TEST_CASE("ROOMS preserves courses without duplicates") {

    std::vector<Course> courses = {
        { "A", 540, 600, 10 },
        { "B", 550, 620, 20 },
        { "C", 600, 660, 30 },
        { "D", 630, 700, 40 },
        { "E", 700, 750, 50 }
    };

    auto rooms = allocateClassrooms(courses);

    std::set<std::string> seen;

    for (const auto& room : rooms) {
        REQUIRE_FALSE(room.empty());

        for (const Course& c : room) {

            CHECK(seen.insert(c.id).second);

            bool found = false;

            for (const Course& original : courses) {
                if (c.id == original.id &&
                    c.start == original.start &&
                    c.finish == original.finish &&
                    c.enrollments == original.enrollments) {

                    found = true;
                    break;
                }
            }

            CHECK(found);
        }

        for (std::size_t i = 1; i < room.size(); ++i) {
            CHECK(room[i - 1].finish <= room[i].start);
        }
    }

    CHECK(seen.size() == courses.size());
}


TEST_CASE("Large input preserves selected courses") {

    std::vector<Course> courses = {
        { "F", 700, 760, 9 },
        { "C", 600, 660, 8 },
        { "A", 540, 600, 6 },
        { "E", 660, 720, 20 },
        { "B", 570, 630, 30 },
        { "G", 720, 780, 10 },
        { "D", 630, 700, 7 }
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    auto countResult = selectCourses(sortedCourses);
    auto dpResult = selectCoursesDP(sortedCourses);

    auto checkSelection = [&](const std::vector<Course>& selected) {

        std::set<std::string> seen;

        for (const Course& c : selected) {

            CHECK(seen.insert(c.id).second);

            bool found = false;

            for (const Course& original : courses) {
                if (c.id == original.id &&
                    c.start == original.start &&
                    c.finish == original.finish &&
                    c.enrollments == original.enrollments) {

                    found = true;
                    break;
                }
            }

            CHECK(found);
        }

        for (std::size_t i = 1; i < selected.size(); ++i) {
            CHECK(selected[i - 1].finish <= selected[i].start);
        }
        };

    checkSelection(countResult);
    checkSelection(dpResult);
}


TEST_CASE("ROOMS reuses available classrooms") {

    std::vector<Course> courses = {
        { "E", 700, 760, 5 },
        { "B", 550, 650, 8 },
        { "D", 650, 700, 6 },
        { "A", 540, 600, 4 },
        { "C", 600, 680, 7 }
    };

    auto rooms = allocateClassrooms(courses);

    REQUIRE(rooms.size() == 2);

    REQUIRE(rooms[0].size() == 3);
    REQUIRE(rooms[1].size() == 2);

    CHECK(rooms[0][0].id == "A");
    CHECK(rooms[0][1].id == "C");
    CHECK(rooms[0][2].id == "E");

    CHECK(rooms[1][0].id == "B");
    CHECK(rooms[1][1].id == "D");

    CHECK(minClassroomsExhaustive(courses) == 2);
}
