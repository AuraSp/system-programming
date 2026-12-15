#pragma once

#include "Person.h"

template <typename Container>
void splitStrategy1(
    const Container& students,
    Container& passed,
    Container& failed)
{
    for (const Person& student : students)
    {
        if (student.getFinalGrade() < 5.0)
            failed.push_back(student);
        else
            passed.push_back(student);
    }
}

template <typename Container>
void splitStrategy2(
    Container& students,
    Container& failed)
{
    auto kept = students.begin();

    for (auto current = students.begin(); current != students.end(); ++current)
    {
        if (current->getFinalGrade() < 5.0)
        {
            failed.push_back(*current);
        }
        else
        {
            if (kept != current)
                *kept = *current;

            ++kept;
        }
    }

    students.erase(kept, students.end());
}