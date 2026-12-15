#pragma once

#include <list>
#include <deque>
#include <type_traits>

#include "Person.h"
#include <algorithm>
#include <vector>

inline bool nameAscending(const Person& a, const Person& b)
{
    return a.getName() < b.getName();
}

inline bool nameDescending(const Person& a, const Person& b)
{
    return a.getName() > b.getName();
}

inline bool gradeAscending(const Person& a, const Person& b)
{
    return a.getFinalGrade() < b.getFinalGrade();
}

inline bool gradeDescending(const Person& a, const Person& b)
{
    return a.getFinalGrade() > b.getFinalGrade();
}

template <typename Container>
void sortStudents(Container& students, int choice)
{
    auto compare = nameAscending;

    switch (choice)
    {
    case 0:
        compare = nameAscending;
        break;
    case 1:
        compare = nameDescending;
        break;
    case 2:
        compare = gradeAscending;
        break;
    case 3:
        compare = gradeDescending;
        break;
    }

    if constexpr (std::is_same_v<Container, std::list<Person>>) //lets compiler choose correct sorting method based on container type
    {
        students.sort(compare);
    }
    else
    {
        std::sort(students.begin(), students.end(), compare);
    }
}