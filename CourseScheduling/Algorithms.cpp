#include "Algorithms.h"

namespace {

    bool comesBefore(const Course& a, const Course& b) {
        if (a.finish != b.finish)
            return a.finish < b.finish;

        if (a.start != b.start)
            return a.start < b.start;

        return a.id < b.id;
    }
    bool comesBeforeStart(const Course& a, const Course& b) {
        if (a.start != b.start)
            return a.start < b.start;

        if (a.finish != b.finish)
            return a.finish < b.finish;

        return a.id < b.id;
    }

    void mergeParts(std::vector<Course>& courses,
        std::vector<Course>& temp,
        std::size_t left,
        std::size_t mid,
        std::size_t right, bool sortByStart) {

        std::size_t i = left;
        std::size_t j = mid;
        std::size_t k = left;

        while (i < mid && j < right) {

            bool rightFirst = sortByStart
                ? comesBeforeStart(courses[j], courses[i])
                : comesBefore(courses[j], courses[i]);

            if (!rightFirst) {

                temp[k++] = courses[i++];
            }
            else {
                temp[k++] = courses[j++];
            }
        }

        while (i < mid)
            temp[k++] = courses[i++];

        while (j < right)
            temp[k++] = courses[j++];

        for (std::size_t p = left; p < right; ++p)
            courses[p] = temp[p];
    }


    void mergeSortRange(std::vector<Course>& courses,
        std::vector<Course>& temp,
        std::size_t left,
        std::size_t right,
        bool sortByStart) {

        if (right - left <= 1)
            return;

        std::size_t mid = left + (right - left) / 2;

        mergeSortRange(courses, temp, left, mid, sortByStart);
        mergeSortRange(courses, temp, mid, right, sortByStart);

        mergeParts(courses, temp, left, mid, right, sortByStart);
    }


    void sortCoursesByStart(std::vector<Course>& courses) {
        std::vector<Course> temp(courses.size());

        mergeSortRange(courses, temp, 0, courses.size(), true);
    }

}

void mergeSort(std::vector<Course>& courses) {
    std::vector<Course> temp(courses.size());

    mergeSortRange(courses, temp, 0, courses.size(), false);
}


std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses) {

    std::vector<Course> selected;

    bool hasLastCourse = false;
    int lastFinish = 0;

    for (const Course& course : sortedCourses) {
        if (!hasLastCourse ||
            course.start >= lastFinish) {

            selected.push_back(course);
            lastFinish = course.finish;
            hasLastCourse = true;
        }
    }

    return selected;
}

std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses) {

    std::vector<Course> sortedCourses = courses;
    sortCoursesByStart(sortedCourses);

    std::vector<std::vector<Course>> rooms;
    std::vector<int> lastFinish;

    for (const Course& course : sortedCourses) {

        std::size_t bestRoom = rooms.size();

        for (std::size_t i = 0; i < rooms.size(); ++i) {

            if (lastFinish[i] <= course.start) {

                if (bestRoom == rooms.size() ||
                    lastFinish[i] < lastFinish[bestRoom]) {

                    bestRoom = i;
                }
            }
        }

        if (bestRoom == rooms.size()) {
            rooms.push_back({ course });
            lastFinish.push_back(course.finish);
        }
        else {
            rooms[bestRoom].push_back(course);
            lastFinish[bestRoom] = course.finish;
        }
    }

    return rooms;
}

    std::vector<Course> selectCoursesDP(
        const std::vector<Course>&sortedCourses) {

        std::size_t n = sortedCourses.size();

        std::vector<int> previous(n, -1);

        for (std::size_t j = 0; j < n; ++j) {
            for (std::size_t i = j; i > 0; --i) {
                std::size_t k = i - 1;

                if (sortedCourses[k].finish <=
                    sortedCourses[j].start) {

                    previous[j] = static_cast<int>(k);
                    break;
                }
            }
        }

        std::vector<long long> dp(n + 1, 0);

        for (std::size_t j = 1; j <= n; ++j) {
            long long take = sortedCourses[j - 1].enrollments
                + dp[previous[j - 1] + 1];

            long long skip = dp[j - 1];

            dp[j] = (take > skip) ? take : skip;
        }

        std::vector<Course> selected;
        std::size_t j = n;

        while (j > 0) {
            long long take = sortedCourses[j - 1].enrollments
                + dp[previous[j - 1] + 1];

            if (take > dp[j - 1]) {
                selected.push_back(sortedCourses[j - 1]);
                j = static_cast<std::size_t>(previous[j - 1] + 1);
            }
            else {
                --j;
            }
        }

        std::vector<Course> result;

        for (std::size_t i = selected.size(); i > 0; --i) {
            result.push_back(selected[i - 1]);
        }

        return result;
    }

    std::size_t optimalCountExhaustive(
        const std::vector<Course>& courses) {

        std::size_t n = courses.size();
        std::size_t best = 0;

        // Exhaustive tests use at most 5 courses.
        unsigned long long total = 1ULL << n;

        for (unsigned long long mask = 0; mask < total; ++mask) {

            bool valid = true;
            std::size_t count = 0;

            for (std::size_t i = 0; i < n; ++i) {
                if ((mask & (1ULL << i)) == 0)
                    continue;

                ++count;

                for (std::size_t j = i + 1; j < n; ++j) {
                    if ((mask & (1ULL << j)) == 0)
                        continue;

                    bool overlap =
                        courses[i].start < courses[j].finish &&
                        courses[j].start < courses[i].finish;

                    if (overlap) {
                        valid = false;
                    }
                }
            }

            if (valid && count > best) {
                best = count;
            }
        }

        return best;
    }


    long long optimalEnrollmentsExhaustive(
        const std::vector<Course>& courses) {

        std::size_t n = courses.size();
        long long best = 0;

        unsigned long long total = 1ULL << n;

        for (unsigned long long mask = 0; mask < total; ++mask) {

            bool valid = true;
            long long sum = 0;

            for (std::size_t i = 0; i < n; ++i) {
                if ((mask & (1ULL << i)) == 0)
                    continue;

                sum += courses[i].enrollments;

                for (std::size_t j = i + 1; j < n; ++j) {
                    if ((mask & (1ULL << j)) == 0)
                        continue;

                    bool overlap =
                        courses[i].start < courses[j].finish &&
                        courses[j].start < courses[i].finish;

                    if (overlap) {
                        valid = false;
                    }
                }
            }

            if (valid && sum > best) {
                best = sum;
            }
        }

        return best;
    }


    namespace {

        void tryAllRoomAssignments(
            const std::vector<Course>& courses,
            std::size_t index,
            std::vector<std::vector<std::size_t>>& rooms,
            std::size_t& best) {

            if (index == courses.size()) {
                if (rooms.size() < best)
                    best = rooms.size();
                return;
            }

            if (rooms.size() >= best)
                return;

            const Course& current = courses[index];

            for (std::size_t r = 0; r < rooms.size(); ++r) {
                bool available = true;

                for (std::size_t previous : rooms[r]) {
                    const Course& other = courses[previous];

                    bool overlap =
                        current.start < other.finish &&
                        other.start < current.finish;

                    if (overlap) {
                        available = false;
                        break;
                    }
                }

                if (available) {
                    rooms[r].push_back(index);

                    tryAllRoomAssignments(
                        courses, index + 1, rooms, best);

                    rooms[r].pop_back();
                }
            }

            rooms.push_back({ index });

            tryAllRoomAssignments(
                courses, index + 1, rooms, best);

            rooms.pop_back();
        }

    }

    std::size_t minClassroomsExhaustive(
        const std::vector<Course>& courses) {

        std::vector<std::vector<std::size_t>> rooms;
        std::size_t best = courses.size() + 1;

        tryAllRoomAssignments(courses, 0, rooms, best);

        return best;
    }
