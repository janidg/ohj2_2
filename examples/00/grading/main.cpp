/*
#############################################################################
# COMP.CS.110 Programming 2: Techniques                                     #
# Example: Grade calculator                                                 #
# File: main.cpp                                                            #
# Description: Counts the total grade of the course based on the points     #
#              collected in different categories (N, P1, P2, B),            #
#              and the exam grade                                           #
# Notes: * Points from normal exercises, projects 1&2, bonus points, and    #
#          exam grade are given in the same line, separated by an empty     #
#          space.                                                           #
#############################################################################
*/

// Do not care about the lines enclosed by the directives #ifndef and #endif.
#ifdef BUILD_PYTHON_MODULE
    #include <pybind11/pybind11.h>
    namespace py = pybind11;
#endif


#include <iostream>
#include <sstream>  // needed for ostringstream

using namespace std;

// The constant values below are valid at the beginning of the course.
// At the end of the course, if you use this program to calculate your total
// grade, check the values and update them identical with those in Plussa,
// if needed.
const unsigned int MAX_P_POINTS_PER_PROJECT = 50;
const unsigned int MAX_P_POINTS = 2 * MAX_P_POINTS_PER_PROJECT;
const unsigned int MAX_N_POINTS = 650;
const unsigned int MAX_B_POINTS = 10;


// Prints the values of the constants used in calculations to a string and
// returns the string.
string print_constants() {
    ostringstream outputstream{""};

    outputstream << "The program uses the following values for constants:" << endl;
    outputstream << "  MAX_P_POINTS: " << MAX_P_POINTS << endl;
    outputstream << "  MAX_N_POINTS: " << MAX_N_POINTS << endl;
    outputstream << "  MAX_B_POINTS: " << MAX_B_POINTS << endl;
    outputstream << "Update the values, if they do not match with those in Plussa.";

    return outputstream.str();
}


// Informs about invalid (too big) N, P, and B points, as well as exam grade.
// Returns true, if all these are valid, otherwise returns false.
bool is_valid_inputs(unsigned int n, unsigned int p1,
                     unsigned int p2, unsigned int b,
                     unsigned int exam) {
    bool is_valid = true;

    if( n > MAX_N_POINTS ) {
        cout << "Impossible normal exercise points" << endl;
        is_valid = false;
    }

    if( p1 > MAX_P_POINTS_PER_PROJECT or p2 > MAX_P_POINTS_PER_PROJECT ) {
        cout << "Impossible project points" << endl;
        is_valid = false;
    }

    if( b > MAX_B_POINTS ) {
        cout << "Impossible bonus points" << endl;
        is_valid = false;
    }

    if( exam > 5 ) {
        cout << "Impossible exam grade" << endl;
        is_valid = false;
    }

    return is_valid;
}


// Calculates score from weekly exercises based on N and B points.
unsigned int score_from_weekly_exercises(unsigned int n, unsigned int b) {
    double percents = ((n + b) * 100.0) / MAX_N_POINTS;

    if( percents < 50.0 ) { return 0; }
    if( percents < 60.0 ) { return 1; }
    if( percents < 70.0 ) { return 2; }
    if( percents < 80.0 ) { return 3; }
    if( percents < 90.0 ) { return 4; }
    return 5;
}


// Calculates score from projects.
unsigned int score_from_projects(unsigned int p1, unsigned int p2) {
    // A project not done or just 1 point from automated tests
    if( p1 <= 1 or p2 <= 1 ) { return 0; }

    // Both projects done
    unsigned int total_p = p1 + p2;

    if( total_p < 50 ) { return 0; }
    if( total_p < 60 ) { return 1; }
    if( total_p < 70 ) { return 2; }
    if( total_p < 80 ) { return 3; }
    if( total_p < 90 ) { return 4; }
    return 5;
}


// Calculates the total grade.
unsigned int total_grade(unsigned int n,      // Weekly exercise points
                         unsigned int p1,     // Project 1 points
                         unsigned int p2,     // Project 2 points
                         unsigned int b,      // Bonus points
                         unsigned int exam) { // Exam grade

    // Taking scores from weekly exercises and projects
    unsigned int w_score = score_from_weekly_exercises(n, b);
    unsigned int p_score = score_from_projects(p1, p2);

    // Weekly exercises, projects, and exam must be passed
    if( w_score == 0 or p_score == 0 or exam == 0 ) {
        return 0;
    }

    // Count the mean between three numbers
    double mean = (w_score + p_score + exam) / 3.0;

    // A special case:
    // with the exam grade 1, the total grade cannot be more than 3
    // (and 3.5 is the smallest number rounding to 4).
    if( exam == 1 and mean >= 3.5 ) {
        return 3;
    }

    // Casting from double to int discards the digits after the decimal point.
    // By adding 0.5 before casting has the effect that decimal values
    // greater than and equal to 0.5 are rounded upwards, while
    // decimal values less than 0.5 are rounded downwards.
    return static_cast<unsigned int>(mean + 0.5);
}


// Do not care about the lines enclosed by the directives #ifndef and #endif.
#ifdef BUILD_PYTHON_MODULE
    PYBIND11_MODULE(arvosanalib, m, py::mod_gil_not_used()) {
        m.doc() = "Työkalut kurssiarvosanan koostaminen osasuorituksista.";

        m.def("laske_kokonaisarvosana", &calculate_total_grade, "Lasketaan kokonaisarvosana osasuorituksista.");
    }
#endif


// Main function.
// Asks for five input values (points from categories N, P1, P2, B,
// and the exam grade), checks their validity, and prints scores from
// weekly exercises and projects, as well as the total grade.
int main() {
    cout << print_constants() << endl << endl;

    unsigned int n = 0;
    unsigned int p1 = 0;
    unsigned int p2 = 0;
    unsigned int b = 0;
    unsigned int exam_grade = 0;

    cout << "Enter points from categories N, P1, P2, B, and exam grade: ";
    cin >> n;
    cin >> p1;
    cin >> p2;
    cin >> b;
    cin >> exam_grade;

    if( is_valid_inputs(n, p1, p2, b, exam_grade) ) {
        unsigned int w_score = score_from_weekly_exercises(n, b);
        unsigned int p_score = score_from_projects(p1, p2);
        cout << "-> Score from weekly exercises: "
             << w_score << endl;
        cout << "-> Score from projects:         "
             << p_score << endl;
        cout << "-> Total grade:                 "
             << total_grade(n, p1, p2, b, exam_grade) << endl;
    }
}
