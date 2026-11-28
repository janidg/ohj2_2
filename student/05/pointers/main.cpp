#include <iostream>
#include <vector>

using namespace std;

struct Student
{
    string name_;
    string birth_day_;
};

// Prints the given student and preceding text if such is given.
void print(Student* student, const string& pre_text = "")
{
    cout << pre_text;
    if(student)
    {
        cout << student->name_ << " --- " << student->birth_day_ << endl;
    }
    else
    {
        cout << "None" << endl;
    }
}

// TODO: Write the new functions here

// Returns the first student in the given course who has the given name
// and birth day. Returns nullptr, if no such student is found.
Student* find_first_occurrence(const string& name, const string& birth_day,
                               const vector<Student*>& course)
{
    for ( Student* student : course )
    {
        if ( student != nullptr and student->name_ == name
             and student->birth_day_ == birth_day )
        {
            return student;
        }
    }
    return nullptr;
}

// Prints the students that are in both of the given courses, i.e.
// the same student (the same object) is found from both courses.
void find_same(const vector<Student*>& course1,
               const vector<Student*>& course2)
{
    for ( Student* student1 : course1 )
    {
        for ( Student* student2 : course2 )
        {
            if ( student1 != nullptr and student1 == student2 )
            {
                print(student1, "* Same student in two courses: ");
            }
        }
    }
}

// Prints the students of the given course that have the same name and
// birth day but are still different students (different objects).
void find_identical(const vector<Student*>& course)
{
    for ( vector<Student*>::size_type i = 0; i < course.size(); ++i )
    {
        for ( vector<Student*>::size_type j = i + 1; j < course.size(); ++j )
        {
            Student* first = course.at(i);
            Student* second = course.at(j);
            if ( first != nullptr and second != nullptr and first != second
                 and first->name_ == second->name_
                 and first->birth_day_ == second->birth_day_ )
            {
                print(first, "* Identical students in a course: ");
            }
        }
    }
}

// Don't remove! Needed for tests.
#ifndef POINTERS_TEST
#define POINTERS_TEST
// Don't remove! Needed for tests.

// Main function (an example test case)
int main()
{
    // Students
    Student stud1{"Mortti", "2001-01-01"};
    Student stud2{"Vertti", "2002-02-02"};
    Student stud3{"Mortti", "2001-01-01"};

    // Assigning students to courses
    vector<Student*> prog1 = {nullptr, &stud1, &stud2};
    vector<Student*> prog2 = {&stud1, &stud2, nullptr, &stud3};
    vector<Student*> prog3 = {&stud1, &stud3};

    // Different seaches
    cout << "Seaching for same students from two different courses" << endl;
    find_same(prog1, prog2);

    cout << endl << "Searching for identical students from a course" << endl;
    find_identical(prog3);

    cout << endl << "Searching for a certain student from a course" << endl;
    Student* wanted = find_first_occurrence("Mortti", "2001-01-01", prog1);
    print(wanted, "* ");
    wanted = find_first_occurrence("Mortti", "2002-02-02", prog1);
    print(wanted, "* ");

    return EXIT_SUCCESS;
}

// Don't remove! Needed for tests.
#endif //POINTERS_TEST
// Don't remove! Needed for tests.
